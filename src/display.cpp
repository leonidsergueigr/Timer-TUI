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

const auto background = Color::RGB(24, 24, 24);
const auto top = Color::RGB(59, 59, 59);
const auto bottom = Color::RGB(40, 40, 40);
const auto hinge = Color::RGB(17, 17, 17);
const auto rim = Color::RGB(105, 105, 105);
const auto ivory = Color::RGB(246, 245, 241);
const auto silver = Color::RGB(208, 207, 203);
const auto muted = Color::RGB(166, 165, 159);
const auto amber = Color::RGB(255, 186, 74);
const auto amber_soft = Color::RGB(215, 157, 69);

Element ModeTab(std::string_view label, bool active) {
  return text(" " + std::string(label) + " ") | bold |
         color(active ? amber : muted) | bgcolor(active ? top : background);
}

Element Card(int value, std::string_view label, bool selected) {
  constexpr int hinge_row = 3;
  Elements face;
  for (int row = 0; row < std::ssize(digit_glyphs[0]); ++row) {
    const bool is_hinge = row == hinge_row;
    const char* ink = is_hinge ? "▀" : "█";
    std::string line = "  ";
    for (int digit : {value / 10, value % 10}) {
      for (char pixel : digit_glyphs[digit][row]) {
        line += pixel == '#' ? ink : " ";
      }
      line += "  ";
    }
    const auto surface = is_hinge ? hinge : (row < hinge_row ? top : bottom);
    face.push_back(text(std::move(line)) |
                   color(row <= hinge_row ? ivory : silver) | bgcolor(surface));
  }

  return vbox(
      {vbox(std::move(face)) | borderStyled(ROUNDED, selected ? amber : rim),
       text(std::string(label)) | hcenter |
           color(selected ? amber : amber_soft)});
}

Element CompactField(int value, char unit, bool selected) {
  const auto number = (value < 10 ? "0" : "") + std::to_string(value);
  return text(" " + number + unit + " ") | bold |
         color(selected ? amber : ivory) | bgcolor(selected ? top : bottom);
}

Element Shortcut(std::string_view key, std::string_view action) {
  return hbox({text(std::string(key)) | bold | color(ivory),
               text(" " + std::string(action)) | color(muted)});
}

Element StatusLine(const Timer& timer, const Messages& messages) {
  switch (timer.status()) {
    case Status::Ready:
      if (timer.mode() == Mode::Countdown && timer.displayed().count() == 0) {
        return text(std::string(messages.set_duration)) | color(amber);
      }
      return text(std::string(messages.ready)) | color(muted);
    case Status::Running:
      return text(std::string(messages.running)) | color(ivory);
    case Status::Paused:
      return text(std::string(messages.paused)) | color(muted);
    case Status::Finished:
      return text(std::string(timer.mode() == Mode::Countdown
                                  ? messages.elapsed
                                  : messages.limit_reached)) |
             bold | color(amber);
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
                           bool language_saved, int width, int height) {
  const bool countdown = timer.mode() == Mode::Countdown;
  const bool editable = countdown && timer.status() != Status::Running;
  const bool large = width >= 64 && height >= 21;
  const bool wide = width >= 60;

  auto modes = hbox({ModeTab(messages.countdown, countdown), text(" "),
                     ModeTab(messages.stopwatch, !countdown)});

  Elements fields;
  for (int field = 0; field < std::ssize(units); ++field) {
    if (field > 0) {
      fields.push_back(text(large ? "   " : " "));
    }
    const int value = FieldValue(timer.displayed(), field);
    const bool focused = editable && field == selected;
    fields.push_back(large ? Card(value, messages.units[field], focused)
                           : CompactField(value, "hms"[field], focused));
  }

  auto play = Shortcut(messages.space, StartAction(timer.status(), messages));
  auto mode = Shortcut("Tab", "Mode");
  auto reset = Shortcut(
      "R", countdown ? messages.reset_countdown : messages.reset_stopwatch);
  auto quit = Shortcut("Q", messages.quit);
  auto edit = editable ? hbox({Shortcut("← →", messages.field), text("   "),
                               Shortcut("↑ ↓ / 0–9", messages.duration)})
                       : text("");

  std::string language_setting =
      std::string(messages.language) + " · " + std::string(language);
  if (!language_saved) {
    language_setting += " · ";
    language_setting += messages.session_only;
  }

  Elements content{modes | hcenter, StatusLine(timer, messages) | hcenter};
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
  content.push_back(Shortcut("L", language_setting) | hcenter);
  return vbox(std::move(content)) | center | bgcolor(background);
}

}
