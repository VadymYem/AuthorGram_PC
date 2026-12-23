#pragma once

#include <rpl/producer.h>

#include <cstdint>

namespace Window {
class SessionController;
} // namespace Window

namespace AuthorGram::Interface {

struct ModernGlassConfig {
	bool enabled = false;
	int blurIntensity = 65;
	int outlineStyle = 1; // 0 = Hidden, 1 = Glare / Specular, 2 = Subtle Solid
};

[[nodiscard]] ModernGlassConfig LoadModernGlassConfig();
void SaveModernGlassConfig(const ModernGlassConfig &cfg);
[[nodiscard]] bool IsModernGlassAllowed(int64_t userId);
[[nodiscard]] rpl::producer<> ModernGlassChanges();
void ShowModernGlassBox(Window::SessionController *controller);

} // namespace AuthorGram::Interface
