#include "authorgram/hooks/media/media_convert.h"

#include "api/api_common.h"
#include "apiwrap.h"
#include "base/weak_ptr.h"
#include "chat_helpers/compose/compose_show.h"
#include "core/file_location.h"
#include "data/data_chat_participant_status.h"
#include "data/data_peer.h"
#include "data/data_msg_id.h"
#include "data/data_session.h"
#include "ffmpeg/ffmpeg_bytes_io_wrap.h"
#include "ffmpeg/ffmpeg_utility.h"
#include "history/history.h"
#include "lang/lang_keys.h"
#include "main/main_session.h"
#include "media/audio/media_audio.h"
#include "media/media_video_encode.h"
#include "settings.h"
#include "ui/toast/toast.h"

#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QJsonDocument>
#include <QtCore/QJsonObject>
#include <QtCore/QStringList>

#include <algorithm>
#include <cmath>
#include <vector>

namespace AuthorGram::Hooks {
namespace {

constexpr auto kRoundSize = 384;
constexpr auto kMaxRoundDurationMs = crl::time(60'000);
constexpr auto kVoiceSampleRate = 48000;
constexpr auto kVoiceBitrate = 32000;
constexpr auto kMaxVoiceDurationMs = crl::time(60 * 60 * 1000);

struct TranscodeVoiceResult {
	QByteArray oggBytes;
	VoiceWaveform waveform;
	crl::time durationMs = 0;
};

[[nodiscard]] bool EncodeOpusFrame(
		not_null<AVCodecContext*> enc,
		not_null<AVFrame*> frame,
		not_null<AVFormatContext*> output,
		not_null<AVStream*> outStream,
		FFmpeg::Packet &outPacket) {
	if (avcodec_send_frame(enc, frame) < 0) {
		return false;
	}
	while (true) {
		const auto ret = avcodec_receive_packet(enc, &outPacket.fields());
		if (ret == AVERROR(EAGAIN) || ret == AVERROR_EOF) {
			return true;
		} else if (ret < 0) {
			return false;
		}
		auto &pkt = outPacket.fields();
		av_packet_rescale_ts(&pkt, enc->time_base, outStream->time_base);
		pkt.stream_index = outStream->index;
		const auto writeRes = av_interleaved_write_frame(output, &pkt);
		av_packet_unref(&pkt);
		if (writeRes < 0) {
			return false;
		}
	}
}

[[nodiscard]] TranscodeVoiceResult ConvertPathToOggOpus(const QString &path) {
	using namespace FFmpeg;
	auto result = TranscodeVoiceResult();

	ReadFileWrap readWrap;
	readWrap.file.setFileName(path);
	if (!readWrap.file.open(QIODevice::ReadOnly)) {
		return result;
	}
	auto input = MakeFormatPointer(
		&readWrap,
		&ReadFileWrap::Read,
		nullptr,
		&ReadFileWrap::Seek);
	if (!input) {
		return result;
	}
	if (avformat_find_stream_info(input.get(), nullptr) < 0) {
		return result;
	}
	const auto streamId = av_find_best_stream(
		input.get(),
		AVMEDIA_TYPE_AUDIO,
		-1,
		-1,
		nullptr,
		0);
	if (streamId < 0) {
		return result;
	}
	const auto inStream = input->streams[streamId];
	auto decoder = MakeCodecPointer({
		.parameters = inStream->codecpar,
		.timeBase = inStream->time_base,
	});
	if (!decoder
		|| decoder->sample_fmt == AV_SAMPLE_FMT_NONE
		|| decoder->sample_rate <= 0) {
		return result;
	}

	auto writeWrap = WriteBytesWrap();
	auto output = MakeWriteFormatPointer(
		&writeWrap,
		nullptr,
		&WriteBytesWrap::Write,
		&WriteBytesWrap::Seek,
		QByteArray("opus"));
	if (!output) {
		return result;
	}
	const auto encCodec = avcodec_find_encoder(AV_CODEC_ID_OPUS);
	if (!encCodec) {
		return result;
	}
	const auto outStream = avformat_new_stream(output.get(), encCodec);
	if (!outStream) {
		return result;
	}
	auto encoder = CodecPointer(avcodec_alloc_context3(encCodec));
	if (!encoder) {
		return result;
	}
	av_opt_set_int(encoder.get(), "refcounted_frames", 1, 0);
	encoder->sample_fmt = AV_SAMPLE_FMT_FLTP;
	encoder->bit_rate = kVoiceBitrate;
	av_channel_layout_default(&encoder->ch_layout, 1);
	encoder->sample_rate = kVoiceSampleRate;
	encoder->time_base = AVRational{ 1, kVoiceSampleRate };
	if (output->oformat->flags & AVFMT_GLOBALHEADER) {
		encoder->flags |= AV_CODEC_FLAG_GLOBAL_HEADER;
	}
	if (avcodec_open2(encoder.get(), encCodec, nullptr) < 0) {
		return result;
	}
	if (avcodec_parameters_from_context(outStream->codecpar, encoder.get()) < 0) {
		return result;
	}
	outStream->time_base = encoder->time_base;
	if (avformat_write_header(output.get(), nullptr) < 0) {
		return result;
	}

	auto dstLayout = AVChannelLayout();
	av_channel_layout_default(&dstLayout, 1);
	auto srcLayout = AVChannelLayout();
	if (decoder->ch_layout.nb_channels > 0) {
		av_channel_layout_copy(&srcLayout, &decoder->ch_layout);
	} else {
		av_channel_layout_default(&srcLayout, std::max(1, inStream->codecpar->ch_layout.nb_channels));
	}
	auto swr = MakeSwresamplePointer(
		&srcLayout,
		decoder->sample_fmt,
		decoder->sample_rate,
		&dstLayout,
		AV_SAMPLE_FMT_FLTP,
		kVoiceSampleRate);
	av_channel_layout_uninit(&srcLayout);
	av_channel_layout_uninit(&dstLayout);
	if (!swr) {
		return result;
	}

	const auto frameSize = (encoder->frame_size > 0) ? encoder->frame_size : 960;
	const auto maxTotalSamples = int64(kMaxVoiceDurationMs) * kVoiceSampleRate / 1000;
	auto inPacket = Packet();
	auto outPacket = Packet();
	auto decFrame = MakeFramePointer();
	auto encFrame = MakeFramePointer();
	if (!decFrame || !encFrame) {
		return result;
	}
	encFrame->format = AV_SAMPLE_FMT_FLTP;
	av_channel_layout_default(&encFrame->ch_layout, 1);
	encFrame->sample_rate = kVoiceSampleRate;
	encFrame->nb_samples = frameSize;
	if (av_frame_get_buffer(encFrame.get(), 0) < 0) {
		return result;
	}

	auto pending = std::vector<float>();
	pending.reserve(frameSize * 4);
	auto nextPts = int64(0);
	auto ok = true;

	const auto flushPending = [&](bool padLast) {
		while (ok && int(pending.size()) >= frameSize) {
			if (av_frame_make_writable(encFrame.get()) < 0) {
				ok = false;
				return;
			}
			std::copy_n(
				pending.data(),
				frameSize,
				reinterpret_cast<float*>(encFrame->data[0]));
			pending.erase(pending.begin(), pending.begin() + frameSize);
			encFrame->nb_samples = frameSize;
			encFrame->pts = nextPts;
			nextPts += frameSize;
			ok = EncodeOpusFrame(
				encoder.get(),
				encFrame.get(),
				output.get(),
				outStream,
				outPacket);
		}
		if (ok && padLast && !pending.empty()) {
			if (av_frame_make_writable(encFrame.get()) < 0) {
				ok = false;
				return;
			}
			const auto have = int(pending.size());
			auto *dst = reinterpret_cast<float*>(encFrame->data[0]);
			std::copy_n(pending.data(), have, dst);
			std::fill(dst + have, dst + frameSize, 0.0f);
			pending.clear();
			encFrame->nb_samples = frameSize;
			encFrame->pts = nextPts;
			nextPts += have;
			ok = EncodeOpusFrame(
				encoder.get(),
				encFrame.get(),
				output.get(),
				outStream,
				outPacket);
		}
	};

	const auto drainDecoded = [&](AVFrame *frame) {
		const auto dstCount = av_rescale_rnd(
			swr_get_delay(swr.get(), decoder->sample_rate) + (frame ? frame->nb_samples : 0),
			kVoiceSampleRate,
			decoder->sample_rate,
			AV_ROUND_UP);
		if (dstCount <= 0) {
			return;
		}
		auto chunk = std::vector<float>(size_t(dstCount));
		auto *outPtr = reinterpret_cast<uint8_t*>(chunk.data());
		const auto *inData = frame
			? const_cast<const uint8_t**>(frame->extended_data)
			: nullptr;
		const auto inCount = frame ? frame->nb_samples : 0;
		const auto got = swr_convert(swr.get(), &outPtr, int(dstCount), inData, inCount);
		if (got > 0) {
			pending.insert(pending.end(), chunk.begin(), chunk.begin() + got);
			flushPending(false);
		}
	};

	while (ok && nextPts < maxTotalSamples) {
		const auto readRet = av_read_frame(input.get(), &inPacket.fields());
		if (readRet == AVERROR_EOF) {
			break;
		} else if (readRet < 0) {
			ok = false;
			break;
		}
		if (inPacket.fields().stream_index != streamId) {
			av_packet_unref(&inPacket.fields());
			continue;
		}
		const auto sendRet = avcodec_send_packet(decoder.get(), &inPacket.fields());
		if (sendRet == AVERROR(EAGAIN)) {
			while (ok && nextPts < maxTotalSamples) {
				const auto recRet = avcodec_receive_frame(decoder.get(), decFrame.get());
				if (recRet == AVERROR(EAGAIN) || recRet == AVERROR_EOF) {
					break;
				} else if (recRet < 0) {
					ok = false;
					break;
				}
				drainDecoded(decFrame.get());
				av_frame_unref(decFrame.get());
			}
			avcodec_send_packet(decoder.get(), &inPacket.fields());
			av_packet_unref(&inPacket.fields());
		} else {
			av_packet_unref(&inPacket.fields());
			if (sendRet < 0) {
				continue;
			}
		}
		while (ok && nextPts < maxTotalSamples) {
			const auto recRet = avcodec_receive_frame(decoder.get(), decFrame.get());
			if (recRet == AVERROR(EAGAIN) || recRet == AVERROR_EOF) {
				break;
			} else if (recRet < 0) {
				ok = false;
				break;
			}
			drainDecoded(decFrame.get());
			av_frame_unref(decFrame.get());
		}
	}

	if (ok && nextPts < maxTotalSamples) {
		avcodec_send_packet(decoder.get(), nullptr);
		while (ok && nextPts < maxTotalSamples) {
			const auto recRet = avcodec_receive_frame(decoder.get(), decFrame.get());
			if (recRet == AVERROR(EAGAIN) || recRet == AVERROR_EOF) {
				break;
			} else if (recRet < 0) {
				break;
			}
			drainDecoded(decFrame.get());
			av_frame_unref(decFrame.get());
		}
		drainDecoded(nullptr);
		flushPending(true);
	}
	if (ok) {
		if (avcodec_send_frame(encoder.get(), nullptr) >= 0) {
			while (true) {
				const auto ret = avcodec_receive_packet(encoder.get(), &outPacket.fields());
				if (ret == AVERROR(EAGAIN) || ret == AVERROR_EOF || ret < 0) {
					break;
				}
				auto &pkt = outPacket.fields();
				av_packet_rescale_ts(&pkt, encoder->time_base, outStream->time_base);
				pkt.stream_index = outStream->index;
				if (av_interleaved_write_frame(output.get(), &pkt) < 0) {
					ok = false;
				}
				av_packet_unref(&pkt);
			}
		}
	}
	if (ok && nextPts > 0 && av_write_trailer(output.get()) >= 0 && !writeWrap.content.isEmpty()) {
		result.oggBytes = std::move(writeWrap.content);
		result.durationMs = std::max(crl::time(1000), crl::time(nextPts * 1000 / kVoiceSampleRate));
		result.waveform = audioCountWaveform(Core::FileLocation(), result.oggBytes);
	}
	return result;
}

[[nodiscard]] QString MediaPrefsPath() {
	return cWorkingDir() + u"tdata/authorgram/media_prefs.json"_q;
}

bool &AlwaysHdCache() {
	static bool value = false;
	static bool isLoaded = false;
	if (!isLoaded) {
		isLoaded = true;
		QFile f(MediaPrefsPath());
		if (f.open(QIODevice::ReadOnly)) {
			const auto doc = QJsonDocument::fromJson(f.read(64 * 1024));
			if (doc.isObject()) {
				value = doc.object().value(u"alwaysHdPhotos"_q).toBool(false);
			}
		}
	}
	return value;
}

} // namespace

bool AlwaysSendHdPhotos() {
	return AlwaysHdCache();
}

void SetAlwaysSendHdPhotos(bool enabled) {
	AlwaysHdCache() = enabled;
	QDir().mkpath(cWorkingDir() + u"tdata/authorgram"_q);
	QJsonObject obj;
	obj.insert(u"alwaysHdPhotos"_q, enabled);
	QFile f(MediaPrefsPath());
	if (f.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
		f.write(QJsonDocument(obj).toJson(QJsonDocument::Compact));
	}
}

bool IsConvertibleAudioOrVideoPath(const QString &path) {
	const auto ext = QFileInfo(path).suffix().toLower();
	static const auto kSupported = QStringList{
		u"mp3"_q, u"m4a"_q, u"aac"_q, u"wav"_q, u"flac"_q,
		u"wma"_q, u"ogg"_q, u"opus"_q, u"webm"_q, u"mp4"_q,
		u"mov"_q, u"mkv"_q, u"avi"_q, u"m4v"_q, u"3gp"_q,
	};
	return kSupported.contains(ext);
}

void SendAsRoundVideo(
		std::shared_ptr<ChatHelpers::Show> show,
		not_null<PeerData*> peer,
		const QString &path,
		const Api::SendOptions &options,
		const FullReplyTo &replyTo) {
	if (!show || path.isEmpty()) {
		return;
	}
	if (const auto error = Data::RestrictionError(
			peer,
			ChatRestriction::SendVideoMessages)) {
		Data::ShowSendErrorToast(show, peer, error);
		return;
	}
	show->showToast(tr::lng_authorgram_convert_in_progress(tr::now));
	const auto weakSession = base::make_weak(&show->session());
	const auto peerId = peer->id;
	crl::async([=] {
		const auto info = Media::Encode::ProbeSource(path);
		if (info.empty() || info.duration <= 0) {
			crl::on_main([=] {
				show->showToast(tr::lng_authorgram_convert_failed(tr::now));
			});
			return;
		}
		const auto baseSize = !info.display.isEmpty() ? info.display : info.coded;
		const auto side = std::min(baseSize.width(), baseSize.height());
		if (side <= 0) {
			crl::on_main([=] {
				show->showToast(tr::lng_authorgram_convert_failed(tr::now));
			});
			return;
		}
		const auto duration = std::min(info.duration, kMaxRoundDurationMs);
		auto source = Media::Encode::VideoSource{
			.path = path,
			.exactSize = QSize(kRoundSize, kRoundSize),
			.crop = QRect(
				(baseSize.width() - side) / 2,
				(baseSize.height() - side) / 2,
				side,
				side),
			.from = 0,
			.till = duration,
			.fpsLimit = 30.,
		};
		const auto encoded = Media::Encode::TranscodeVideo(source, nullptr);
		auto rawBytes = QByteArray();
		if (!encoded.path.isEmpty()) {
			QFile f(encoded.path);
			if (f.open(QIODevice::ReadOnly)) {
				rawBytes = f.readAll();
			}
			QFile::remove(encoded.path);
		}
		if (rawBytes.isEmpty()) {
			crl::on_main([=] {
				show->showToast(tr::lng_authorgram_convert_failed(tr::now));
			});
			return;
		}
		const auto finalDuration = (encoded.duration > 0)
			? encoded.duration
			: duration;
		crl::on_main([=, bytes = std::move(rawBytes)]() mutable {
			const auto session = weakSession.get();
			if (!session) {
				return;
			}
			const auto target = session->data().peerLoaded(peerId);
			if (!target) {
				return;
			}
			const auto history = target->owner().history(target);
			auto action = Api::SendAction(history, options);
			action.replyTo = replyTo;
			session->api().sendVoiceMessage(
				std::move(bytes),
				VoiceWaveform(),
				finalDuration,
				true,
				nullptr,
				action);
		});
	});
}

void SendAsVoiceMessage(
		std::shared_ptr<ChatHelpers::Show> show,
		not_null<PeerData*> peer,
		const QString &path,
		const Api::SendOptions &options,
		const FullReplyTo &replyTo) {
	if (!show || path.isEmpty()) {
		return;
	}
	if (const auto error = Data::RestrictionError(
			peer,
			ChatRestriction::SendVoiceMessages)) {
		Data::ShowSendErrorToast(show, peer, error);
		return;
	}
	show->showToast(tr::lng_authorgram_convert_in_progress(tr::now));
	const auto weakSession = base::make_weak(&show->session());
	const auto peerId = peer->id;
	crl::async([=] {
		auto converted = ConvertPathToOggOpus(path);
		if (converted.oggBytes.isEmpty()) {
			crl::on_main([=] {
				show->showToast(tr::lng_authorgram_convert_failed(tr::now));
			});
			return;
		}
		crl::on_main([=, res = std::move(converted)]() mutable {
			const auto session = weakSession.get();
			if (!session) {
				return;
			}
			const auto target = session->data().peerLoaded(peerId);
			if (!target) {
				return;
			}
			const auto history = target->owner().history(target);
			auto action = Api::SendAction(history, options);
			action.replyTo = replyTo;
			session->api().sendVoiceMessage(
				std::move(res.oggBytes),
				std::move(res.waveform),
				res.durationMs,
				false,
				nullptr,
				action);
		});
	});
}

} // namespace AuthorGram::Hooks
