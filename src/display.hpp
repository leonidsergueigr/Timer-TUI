#pragma once

#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/terminal.hpp>

#include "language.hpp"
#include "theme.hpp"
#include "timer.hpp"

namespace minuteur {

ftxui::Element RenderTimer(const Timer& timer, int selected,
                           const Messages& messages, std::string_view language,
                           bool language_saved, const Theme& theme,
                           bool theme_saved, ftxui::Dimensions size);

}
