#include "display.hpp"

#include <iterator>
#include <string>
#include <string_view>
#include <utility>

namespace minuteur {
namespace {
using namespace ftxui;

constexpr std::string_view digit_glyphs[][7] = {
    {" ### ", "## ##", "## ##", "## ##", "## ##", "## ##", " ### "},
    {"  ## ", " ### ", "  ## ", "  ## ", "  ## ", "  ## ", "  ## "},
    {" ### ", "## ##", "   ##", "  ## ", " ##  ", "##   ", "#####"},
    {"#### ", "   ##", "   ##", " ### ", "   ##", "   ##", "#### "},
    {"   ##", "  ###", " ####", "## ##", "#####", "   ##", "   ##"},
    {"#####", "##   ", "##   ", "#### ", "   ##", "## ##", " ### "},
    {" ### ", "##   ", "##   ", "#### ", "## ##", "## ##", " ### "},
    {"#####", "   ##", "  ## ", "  ## ", " ##  ", " ##  ", "##   "},
    {" ### ", "## ##", "## ##", " ### ", "## ##", "## ##", " ### "},
    {" ### ", "## ##", "## ##", " ####", "   ##", "   ##", " ### "},
};

Element ModeTab(std::string_view label, bool active, const Theme& theme) {
  return text(" " + std::string(label) + " ") | bold |
         color(active ? theme.accent : theme.muted) |
         bgcolor(active ? theme.card_top : theme.background);
}

Element Card(int value, std::string_view label, bool selected,
             const Theme& theme) {
  constexpr int hinge_row = 3;
  Elements face;
  for (int row = 0; row < std::ssize(digit_glyphs[0]); ++row) {
    const bool is_hinge = row == hinge_row;
    const auto& ink = is_hinge ? theme.hinge_char : theme.digit_char;
    std::string line = "  ";
    for (int digit : {value / 10, value % 10}) {
      for (char pixel : digit_glyphs[digit][row]) {
        line += pixel == '#' ? ink : " ";
      }
      line += "  ";
    }
    const auto surface =
        is_hinge ? theme.hinge
                 : (row < hinge_row ? theme.card_top : theme.card_bottom);
    face.push_back(
        text(std::move(line)) |
        color(row <= hinge_row ? theme.digit_top : theme.digit_bottom) |
        bgcolor(surface));
  }

  return vbox({vbox(std::move(face)) |
                   borderStyled(theme.border_style,
                                selected ? theme.accent : theme.border),
               text(std::string(label)) | hcenter |
                   (selected ? underlined : nothing) |
                   color(selected ? theme.accent : theme.accent_soft)});
}

Element CompactField(int value, char unit, bool selected, const Theme& theme) {
  const auto number = (value < 10 ? "0" : "") + std::to_string(value);
  return text(" " + number + unit + " ") | bold |
         color(selected ? theme.accent : theme.text) |
         bgcolor(selected ? theme.card_top : theme.card_bottom);
}

Element Shortcut(std::string_view key, std::string_view action,
                 const Theme& theme) {
  return hbox({text(std::string(key)) | bold | color(theme.text),
               text(" " + std::string(action)) | color(theme.muted)});
}

Element StatusLine(const Timer& timer, const Messages& messages,
                   const Theme& theme) {
  switch (timer.status()) {
    case Status::Ready:
      if (timer.mode() == Mode::Countdown && timer.displayed().count() == 0) {
        return text(std::string(messages.set_duration)) | color(theme.accent);
      }
      return text(std::string(messages.ready)) | color(theme.muted);
    case Status::Running:
      return text(std::string(messages.running)) | color(theme.text);
    case Status::Paused:
      return text(std::string(messages.paused)) | color(theme.muted);
    case Status::Finished:
      return text(std::string(timer.mode() == Mode::Countdown
                                  ? messages.elapsed
                                  : messages.limit_reached)) |
             bold | color(theme.accent);
  }
  return text("");
}

std::string_view StartAction(Status status, const Messages& messages) {
  switch (status) {
    case Status::Ready:
      return messages.start;
    case Status::Running:
      return messages.pause;
    case Status::Paused:
      return messages.resume;
    case Status::Finished:
      return messages.restart;
  }
  return {};
}

}

ftxui::Element RenderTimer(const Timer& timer, int selected,
                           const Messages& messages, std::string_view language,
                           bool language_saved, const Theme& theme,
                           bool theme_saved, Dimensions size) {
  const bool countdown = timer.mode() == Mode::Countdown;
  const bool editable = countdown && timer.status() != Status::Running;
  const bool wide = size.dimx >= 60;
  const bool large = size.dimx >= 64 && size.dimy >= 21;

  auto modes = hbox({ModeTab(messages.countdown, countdown, theme), text(" "),
                     ModeTab(messages.stopwatch, !countdown, theme)});

  Elements fields;
  for (int field = 0; field < std::ssize(units); ++field) {
    if (field > 0) {
      fields.push_back(text(large ? "   " : " "));
    }
    const int value = FieldValue(timer.displayed(), field);
    const bool focused = editable && field == selected;
    fields.push_back(large ? Card(value, messages.units[field], focused, theme)
                           : CompactField(value, "hms"[field], focused, theme));
  }

  auto play =
      Shortcut(messages.space, StartAction(timer.status(), messages), theme);
  auto mode = Shortcut("Tab", "Mode", theme);
  auto reset = Shortcut(
      "R", countdown ? messages.reset_countdown : messages.reset_stopwatch,
      theme);
  auto quit = Shortcut("Q", messages.quit, theme);
  auto edit = editable
                  ? hbox({Shortcut("← →", messages.field, theme), text("   "),
                          Shortcut("↑ ↓ / 0–9", messages.duration, theme)})
                  : text("");

  std::string language_setting =
      std::string(messages.language) + " · " + std::string(language);
  if (!language_saved) {
    language_setting += " · ";
    language_setting += messages.session_only;
  }

  std::string theme_setting = std::string(messages.theme) + " · " + theme.name;
  if (theme.ignored_lines > 0) {
    theme_setting += " · " + std::to_string(theme.ignored_lines) + " ";
    theme_setting += theme.ignored_lines == 1 ? messages.ignored_line
                                              : messages.ignored_lines;
  }
  if (!theme_saved) {
    theme_setting += " · " + std::string(messages.session_only);
  }

  Elements content{modes | hcenter,
                   StatusLine(timer, messages, theme) | hcenter};
  if (large) {
    content.push_back(text(""));
  }
  content.push_back(hbox(std::move(fields)) | hcenter);
  if (large) {
    content.push_back(text(""));
  }
  if (wide) {
    content.push_back(
        hbox({play, text("   "), reset, text("   "), mode, text("   "), quit}) |
        hcenter);
  } else {
    content.push_back(hbox({play, text("   "), mode}) | hcenter);
    content.push_back(hbox({reset, text("   "), quit}) | hcenter);
  }
  content.push_back(edit | hcenter);
  content.push_back(Shortcut("L", language_setting, theme) | hcenter);
  content.push_back(Shortcut("T", theme_setting, theme) | hcenter);
  return vbox(std::move(content)) | center | bgcolor(theme.background);
}

}
