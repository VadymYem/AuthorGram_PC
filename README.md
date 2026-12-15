# AuthorGram Desktop

[Official Portal](https://authorche.top/authorgram) · [Releases](https://github.com/VadymYem/AuthorGram_PC/releases) · [Report an Issue](https://github.com/VadymYem/AuthorGram_PC/issues)

[English](#features) · [Українською](#українською)

AuthorGram Desktop is an independent, open-source Telegram client for Windows, macOS, and Linux built on [Telegram Desktop](https://github.com/telegramdesktop/tdesktop). It preserves every official Telegram feature and adds optional customization, translation, voice-to-text, proxy, and privacy enhancements. Every extra feature starts disabled by default—with nothing enabled, AuthorGram behaves just like Telegram Desktop.

---

## Features

### Telegram X Mode & Quick Presets
- **Quick Setup Presets**: On first visit to **Settings → AuthorGram**, pick a preset (*Telegram X*, *Clean interface*, *Privacy first*, *Channel reading*, *Technical details*, *Chinese typography*) with a live preview of every setting before applying it.
- **Telegram X Experience**: Minimalist chrome, compact chat rows, streamlined context menus, and distraction-free reading while keeping translation, filters, and core tools handy.
- **Android Backup Import**: Import your settings cleanly from AuthorGram for Android backups.

### Appearance & Interface
- **Bubbles & Avatars**: Customize bubble and avatar roundness, hide bubble tails, expand message width and channel post width, and customize reply accent colors.
- **Main Menu & Icon**: Customize the main menu title, item order, visible entries, and custom application icon.
- **Online Status & Quiet Hours**: Show exact online indicators in chat lists, headers, profiles, and sender labels; set quiet hours with exceptions for contacts, pinned chats, or mentions.

### Chats, Folders & Navigation
- **Chat List & Folders**: Compact chat list mode, configurable preview lines, hide Stories or Sponsored/Premium promos, set a startup folder, hide "All chats", place Archive inside folders, and show folder unread counters.
- **Navigation & Organization**: Custom chat sorting, local pins, recent chats history, remembered reading positions, jump to first message or date, and stay inside the current chat instead of auto-advancing to the next channel.
- **Chat Cleanup**: Search only chats you already belong to, limit folders to chats you manage, and clean up deleted accounts, unused bots, and silent groups/channels.

### Messages & Composer
- **Timestamps & Details**: Seconds in message timestamps, original forward dates, service message times, message IDs, exact counters, revealed spoilers, and message/sticker technical inspector.
- **Editing & Formatting**: Double-click your own messages to edit, toggle automatic Markdown, set a default code block language, save quick replies, use text replacement rules and a formatting toolbar, and customize composer buttons.
- **Confirmations & Actions**: Optional confirmation dialogs before sending stickers, GIFs, voice/video messages, or starting calls; repeat messages, forward without quote, copy as Markdown, take clean message screenshots, and set local reminders.

### Translation, Transcription & AI (Bring Your Own Key)
- **Flexible Providers**: Configure Cloudflare Workers AI, Google Gemini, OpenAI-compatible APIs, DeepL, DeepLX, Google, Yandex, Microsoft Azure Translator, or Transmart—with connection testing and keys stored in your system keychain/credential manager.
- **Messages, Drafts & Chat Summaries**: Translate individual messages, selected text, drafts before sending, or Instant View articles; summarize unread discussions with language models.
- **Voice & Video Transcription**: Transcribe voice and video messages on demand (or automatically) using your own configured provider.

### Privacy & Security
- **Presentation / Streamer Mode**: Hide the window from screen capture and mask chat titles, previews, and notifications (automatically activates when OBS, Streamlabs, XSplit, or similar software runs).
- **Local Privacy Controls**: Mask your phone number in menus, assign local aliases to users/groups/channels, hide read-time and phone-sharing prompts, and lock AuthorGram settings with a local passcode.
- **Safe Links & QR Tools**: Strip tracking parameters from URLs, inspect full link targets before opening, check session login details/API IDs, and scan QR codes from screen, clipboard, or files.

### Network, Proxies & Auto-Updater
- **Proxy Tools**: Add notes to proxies, sort by latency, remove dead proxies, import proxy subscriptions, auto-pause proxies when a VPN is active, configure custom DNS-over-HTTPS, and check Telegram DC latency.
- **Built-In GitHub Auto-Updater**: Checks [VadymYem/AuthorGram_PC Releases](https://github.com/VadymYem/AuthorGram_PC/releases) automatically (or on demand), verifies SHA-256 checksums against release metadata, prompts with release notes, and downloads/installs updates cleanly.

---

## Download & Install

Stable and pre-release builds are published on the [GitHub Releases](https://github.com/VadymYem/AuthorGram_PC/releases) page, with `SHA256SUMS.txt` and `release.json` checksum manifests alongside every build.

| System | Architecture | Package | File |
| :--- | :--- | :--- | :--- |
| Windows | x86_64 | Portable executable | `AuthorGram-windows-x86_64-portable.exe` |
| Windows | x86_64 | Installer | `AuthorGram-windows-x86_64-setup.exe` |
| macOS | universal | Disk image | `AuthorGram-macos-universal.dmg` |
| Linux | x86_64 | Portable executable | `AuthorGram-linux-x86_64-portable` |
| Linux | x86_64 | AppImage | `AuthorGram-linux-x86_64.AppImage` |

### Windows
Download `-portable.exe` (or `-setup.exe`). Create a folder named `AuthorGramForcePortable` beside the portable executable if you want all data stored locally next to it. If SmartScreen warns about an unrecognized publisher, click **More info → Run anyway**.

### macOS
Open `AuthorGram-macos-universal.dmg` and drag **AuthorGram** to **Applications**. Because ad-hoc builds are not notarized by Apple yet, go to **System Settings → Privacy & Security → Open Anyway** if blocked on first launch.

### Linux
Make the downloaded `AuthorGram-linux-x86_64-portable` or `.AppImage` executable and run it:

```bash
chmod +x AuthorGram-linux-x86_64-portable
./AuthorGram-linux-x86_64-portable
```

### Verify Your Download
Place `SHA256SUMS.txt` in the same folder as your downloaded binary and verify:

```bash
# Linux
sha256sum --ignore-missing -c SHA256SUMS.txt

# macOS
shasum -a 256 --ignore-missing -c SHA256SUMS.txt
```

On Windows PowerShell:

```powershell
(Get-FileHash .\AuthorGram-windows-x86_64-portable.exe).Hash
```

---

## Build from Source

AuthorGram requires your own Telegram API credentials from [my.telegram.org/apps](https://my.telegram.org/apps) via `AUTHORGRAM_API_ID` / `AUTHORGRAM_API_HASH`, `Telegram/build/api_credentials.local.cmake`, or `-DTDESKTOP_API_ID` / `-DTDESKTOP_API_HASH`.

```bash
git clone --recursive https://github.com/VadymYem/AuthorGram_PC.git
```

Follow the platform build guides under [docs/building-linux.md](docs/building-linux.md), [docs/building-mac.md](docs/building-mac.md), and [docs/building-win.md](docs/building-win.md).

---

## Privacy & Disclaimers

- **Privacy & Analytics**: AuthorGram includes zero ads and disables Telegram Desktop's built-in updater and crash reporter. Lightweight anonymous usage analytics (random install ID, app version, OS/arch) can be disabled anytime in Settings → AuthorGram → Privacy.
- **Network Connections**: Besides Telegram servers, AuthorGram only connects to GitHub for update checks (which can be disabled in Settings → AuthorGram) and any external AI/translation/DoH services you explicitly configure with your own API keys.
- **Unofficial Client**: AuthorGram is an independent third-party client built with the [Telegram API](https://core.telegram.org/api). It is not affiliated with or endorsed by Telegram, Nekogram, CherryGram, or InoGram. Use is subject to the [Telegram Terms of Service](https://telegram.org/tos).
- **Credits**: Thanks to Nekogram, CherryGram, and InoGram and their contributors. Parts of AuthorGram are based on or adapted from their open-source work. Telegram Desktop remains the upstream foundation.
- **License**: Licensed under the **GNU GPL v3** (or later) with the Telegram Desktop OpenSSL exception. See [LICENSE](LICENSE) and [LEGAL](LEGAL).

---

## Українською

**AuthorGram Desktop** — незалежний Telegram-клієнт з відкритим вихідним кодом для Windows, macOS та Linux на базі Telegram Desktop.

### Основні можливості
- **Режим X та пресети**: мінімалістичне оформлення у стилі Telegram X, компактний список чатів, швидке налаштування інтерфейсу через готові пресети та імпорт налаштувань із бекапів Android.
- **Інтерфейс та оформлення**: гнучке налаштування заокруглення бульбашок/аватарок, приховування хвостиків, широкі пости в каналах, власне налаштування бокового меню, точні індикатори мережі, тихі години.
- **Переклад, розпізнавання голосу та AI**: підтримка власних ключів (Cloudflare Workers AI, Google Gemini, OpenAI, DeepL, Google, Yandex, Azure Translator) для перекладу повідомлень/чернеток, розпізнавання голосових і відеоповідомлень та підсумків чатів.
- **Приватність та безпека**: режим презентації (приховує вікно та маскує чати під час стрімів у OBS/XSplit), приховування власного номера телефону, локальні псевдоніми, код-пароль на налаштування AuthorGram, очищення трекерів із посилань, перевірка сесій та QR-сканер.
- **Проксі та мережа**: нотатки до проксі, сортування за пінгом, підписки, автопауза під час VPN, власний DoH та перевірка стану дата-центрів.
- **Автоматичне оновлення з GitHub**: вбудована система перевірки нових релізів у `VadymYem/AuthorGram_PC`, перевірка контрольної суми SHA-256 та швидке оновлення безпосередньо з додатку.

Посилання: [Офіційна сторінка](https://authorche.top/authorgram) · [Релізи](https://github.com/VadymYem/AuthorGram_PC/releases) · [Повідомити про помилку](https://github.com/VadymYem/AuthorGram_PC/issues)
