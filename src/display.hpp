#pragma once

#include <ftxui/dom/elements.hpp>

#include "timer.hpp"

namespace minuteur {

ftxui::Element RenderTimer(const Timer& timer, int selected, int width,
                           int height);

}  // namespace minuteur
