#include "authorgram/hooks/services/model.h"

namespace AuthorGram {

std::optional<ServicesConfig> Services() {
	if (ForDevice().invalidKeys().contains(kServicesConfig.key)) {
		LOG(("AuthorGram Error: Invalid services configuration; external services disabled."));
		return std::nullopt;
	}
	auto result = ReadServices(ForDevice().Get(kServicesConfig));
	if (!result) {
		LOG(("AuthorGram Error: Invalid services configuration; external services disabled."));
	}
	return result;
}

bool SetServices(const ServicesConfig &value) {
	const auto raw = WriteServices(value);
	return ServiceSettings::ValidServicesBytes(raw)
		&& ForDevice().Set(kServicesConfig, raw);
}

} // namespace AuthorGram
