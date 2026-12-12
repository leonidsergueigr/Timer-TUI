#include "theme.hpp"

#include <algorithm>
#include <charconv>
#include <fstream>
#include <optional>
#include <string_view>
#include <system_error>
#include <utility>

#include <ftxui/screen/string.hpp>

namespace minuteur {
namespace {

namespace fs = std::filesystem;
using ftxui::Color;

std::string_view Trim(std::string_view value) {
  const auto first = value.find_first_not_of(" \t\r");
  if (first == std::string_view::npos) {
    return {};
  }
  return value.substr(first, value.find_last_not_of(" \t\r") - first + 1);
}

std::optional<Color> ParseColor(std::string_view value) {
  if (value.size() != 7 || value[0] != '#') {
    return std::nullopt;
  }
  unsigned rgb = 0;
  const auto* end = value.data() + value.size();
  const auto [last, error] = std::from_chars(value.data() + 1, end, rgb, 16);
  if (error != std::errc{} || last != end) {
    return std::nullopt;
  }
  return Color::RGB((rgb >> 16) & 0xFF, (rgb >> 8) & 0xFF, rgb & 0xFF);
}

bool ApplySetting(Theme& theme, std::string_view key, std::string_view value) {
  constexpr std::pair<std::string_view, Color Theme::*> colors[] = {
      {"background", &Theme::background},
      {"card_top", &Theme::card_top},
      {"card_bottom", &Theme::card_bottom},
      {"hinge", &Theme::hinge},
      {"border", &Theme::border},
      {"digit_top", &Theme::digit_top},
      {"digit_bottom", &Theme::digit_bottom},
      {"text", &Theme::text},
      {"muted", &Theme::muted},
      {"accent", &Theme::accent},
      {"accent_soft", &Theme::accent_soft},
  };
  for (const auto& [name, member] : colors) {
    if (key == name) {
      const auto color = ParseColor(value);
      if (color) {
        theme.*member = *color;
      }
      return color.has_value();
    }
  }

  if (key == "border_style") {
    constexpr std::pair<std::string_view, ftxui::BorderStyle> styles[] = {
        {"rounded", ftxui::ROUNDED}, {"light", ftxui::LIGHT},
        {"heavy", ftxui::HEAVY},     {"double", ftxui::DOUBLE},
        {"dashed", ftxui::DASHED},   {"none", ftxui::EMPTY},
    };
    for (const auto& [name, style] : styles) {
      if (value == name) {
        theme.border_style = style;
        return true;
      }
    }
    return false;
  }

  if (key == "digit_char" || key == "hinge_char") {
    // Each mark occupies one terminal cell in the digit grid.
    const auto glyphs = ftxui::Utf8ToGlyphs(value);
    if (glyphs.size() != 1 || glyphs.front() != value ||
        ftxui::string_width(value) != 1) {
      return false;
    }
    (key == "digit_char" ? theme.digit_char : theme.hinge_char) = value;
    return true;
  }
  return false;
}

std::vector<Theme> BuiltinThemes() {
  return {
      Theme{},
      {
          .name = "nord",
          .background = Color::RGB(46, 52, 64),
          .card_top = Color::RGB(67, 76, 94),
          .card_bottom = Color::RGB(59, 66, 82),
          .hinge = Color::RGB(36, 41, 51),
          .border = Color::RGB(76, 86, 106),
          .digit_top = Color::RGB(236, 239, 244),
          .digit_bottom = Color::RGB(216, 222, 233),
          .text = Color::RGB(236, 239, 244),
          .muted = Color::RGB(143, 155, 179),
          .accent = Color::RGB(136, 192, 208),
          .accent_soft = Color::RGB(129, 161, 193),
      },
      {
          .name = "gruvbox",
          .background = Color::RGB(40, 40, 40),
          .card_top = Color::RGB(80, 73, 69),
          .card_bottom = Color::RGB(60, 56, 54),
          .hinge = Color::RGB(29, 32, 33),
          .border = Color::RGB(102, 92, 84),
          .digit_top = Color::RGB(251, 241, 199),
          .digit_bottom = Color::RGB(235, 219, 178),
          .text = Color::RGB(235, 219, 178),
          .muted = Color::RGB(168, 153, 132),
          .accent = Color::RGB(250, 189, 47),
          .accent_soft = Color::RGB(215, 153, 33),
          .border_style = ftxui::HEAVY,
      },
      {
          .name = "dracula",
          .background = Color::RGB(40, 42, 54),
          .card_top = Color::RGB(68, 71, 90),
          .card_bottom = Color::RGB(56, 58, 74),
          .hinge = Color::RGB(33, 34, 44),
          .border = Color::RGB(98, 114, 164),
          .digit_top = Color::RGB(248, 248, 242),
          .digit_bottom = Color::RGB(226, 226, 220),
          .text = Color::RGB(248, 248, 242),
          .muted = Color::RGB(139, 149, 189),
          .accent = Color::RGB(255, 121, 198),
          .accent_soft = Color::RGB(189, 147, 249),
      },
      {
          .name = "matrix",
          .background = Color::RGB(0, 0, 0),
          .card_top = Color::RGB(0, 26, 0),
          .card_bottom = Color::RGB(0, 18, 0),
          .hinge = Color::RGB(0, 0, 0),
          .border = Color::RGB(0, 122, 31),
          .digit_top = Color::RGB(57, 255, 20),
          .digit_bottom = Color::RGB(43, 217, 15),
          .text = Color::RGB(125, 255, 107),
          .muted = Color::RGB(60, 158, 60),
          .accent = Color::RGB(57, 255, 20),
          .accent_soft = Color::RGB(31, 158, 11),
          .border_style = ftxui::LIGHT,
          .digit_char = "▓",
      },
      {
          .name = "paper",
          .background = Color::RGB(244, 239, 230),
          .card_top = Color::RGB(255, 253, 247),
          .card_bottom = Color::RGB(235, 228, 214),
          .hinge = Color::RGB(184, 174, 156),
          .border = Color::RGB(140, 130, 115),
          .digit_top = Color::RGB(31, 29, 26),
          .digit_bottom = Color::RGB(53, 50, 45),
          .text = Color::RGB(31, 29, 26),
          .muted = Color::RGB(107, 101, 92),
          .accent = Color::RGB(179, 64, 31),
          .accent_soft = Color::RGB(143, 74, 50),
          .border_style = ftxui::DOUBLE,
      },
      {
          .name = "synthwave",
          .background = Color::RGB(26, 16, 51),
          .card_top = Color::RGB(59, 31, 94),
          .card_bottom = Color::RGB(43, 22, 72),
          .hinge = Color::RGB(18, 10, 36),
          .border = Color::RGB(123, 63, 160),
          .digit_top = Color::RGB(255, 230, 109),
          .digit_bottom = Color::RGB(255, 158, 100),
          .text = Color::RGB(245, 233, 255),
          .muted = Color::RGB(165, 143, 196),
          .accent = Color::RGB(255, 46, 151),
          .accent_soft = Color::RGB(54, 249, 246),
          .border_style = ftxui::HEAVY,
      },
      {
          .name = "minimal",
          .background = Color::RGB(18, 18, 18),
          .card_top = Color::RGB(18, 18, 18),
          .card_bottom = Color::RGB(18, 18, 18),
          .hinge = Color::RGB(18, 18, 18),
          .border = Color::RGB(18, 18, 18),
          .digit_top = Color::RGB(238, 238, 238),
          .digit_bottom = Color::RGB(238, 238, 238),
          .text = Color::RGB(238, 238, 238),
          .muted = Color::RGB(128, 128, 128),
          .accent = Color::RGB(255, 255, 255),
          .accent_soft = Color::RGB(170, 170, 170),
          .border_style = ftxui::EMPTY,
      },
  };
}

void ParseTheme(std::istream& input, Theme& theme) {
  std::string line;
  while (std::getline(input, line)) {
    const auto content = Trim(line);
    if (content.empty() || content.front() == '#') {
      continue;
    }
    const auto equal = content.find('=');
    if (equal == std::string_view::npos ||
        !ApplySetting(theme, Trim(content.substr(0, equal)),
                      Trim(content.substr(equal + 1)))) {
      ++theme.ignored_lines;
    }
  }
}

}

std::vector<Theme> LoadThemes(const fs::path& directory) {
  auto themes = BuiltinThemes();
  if (directory.empty()) {
    return themes;
  }

  std::vector<fs::path> files;
  std::error_code error;
  for (fs::directory_iterator it(directory, error), end; !error && it != end;
       it.increment(error)) {
    std::error_code status_error;
    if (it->path().extension() == ".theme" &&
        it->is_regular_file(status_error)) {
      files.push_back(it->path());
    }
  }
  std::sort(files.begin(), files.end());

  for (const auto& file : files) {
    Theme theme;
    theme.name = file.stem().string();
    if (std::ranges::any_of(theme.name, [](unsigned char character) {
          return character < 0x20 || character == 0x7F;
        })) {
      continue;
    }
    std::ifstream input(file);
    if (!input) {
      continue;
    }
    ParseTheme(input, theme);
    if (const auto index = FindTheme(themes, theme.name)) {
      themes[*index] = std::move(theme);
    } else {
      themes.push_back(std::move(theme));
    }
  }
  return themes;
}

std::optional<std::size_t> FindTheme(const std::vector<Theme>& themes,
                                     std::string_view name) {
  for (std::size_t index = 0; index < themes.size(); ++index) {
    if (themes[index].name == name) {
      return index;
    }
  }
  return std::nullopt;
}

}
