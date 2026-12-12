#pragma once

#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include <ftxui/dom/elements.hpp>

namespace minuteur {

struct Theme {
  std::string name = "classic";
  ftxui::Color background = ftxui::Color::RGB(24, 24, 24);
  ftxui::Color card_top = ftxui::Color::RGB(59, 59, 59);
  ftxui::Color card_bottom = ftxui::Color::RGB(40, 40, 40);
  ftxui::Color hinge = ftxui::Color::RGB(17, 17, 17);
  ftxui::Color border = ftxui::Color::RGB(105, 105, 105);
  ftxui::Color digit_top = ftxui::Color::RGB(246, 245, 241);
  ftxui::Color digit_bottom = ftxui::Color::RGB(208, 207, 203);
  ftxui::Color text = ftxui::Color::RGB(246, 245, 241);
  ftxui::Color muted = ftxui::Color::RGB(166, 165, 159);
  ftxui::Color accent = ftxui::Color::RGB(255, 186, 74);
  ftxui::Color accent_soft = ftxui::Color::RGB(215, 157, 69);
  ftxui::BorderStyle border_style = ftxui::ROUNDED;
  std::string digit_char = "█";
  std::string hinge_char = "▀";
  int ignored_lines = 0;
};

std::vector<Theme> LoadThemes(const std::filesystem::path& directory);
std::optional<std::size_t> FindTheme(const std::vector<Theme>& themes,
                                     std::string_view name);

}
