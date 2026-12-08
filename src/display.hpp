#pragma once

#include <ftxui/dom/elements.hpp>

#include "language.hpp"
#include "timer.hpp"

namespace minuteur {

ftxui::Element RenderTimer(const Timer& timer, int selected,
                           const Messages& messages, std::string_view language,
                           bool language_saved, int width, int height);

}
