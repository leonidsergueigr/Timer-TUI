#include "display.hpp"

#include <array>
#include <string>
#include <string_view>
#include <utility>

namespace minuteur {
namespace {
using namespace ftxui;

constexpr std::array<std::string_view, 3> labels{"HEURES", "MINUTES",
                                                 "SECONDES"};

// A five-column bitmap for each digit. The middle row crosses the hinge.
constexpr std::string_view digits[10][7] = {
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

Element ModeTab(std::string label, bool active) {
  return text(" " + label + " ") | bold | color(active ? amber : muted) |
         bgcolor(active ? top : background);
}

Element Card(int value, std::string label, bool selected) {
  Elements face;
  for (int row = 0; row < 7; ++row) {
    const bool is_hinge = row == 3;
    const std::string blank = "  ";
    std::string line = blank;
    for (int digit : {value / 10, value % 10}) {
      for (char pixel : digits[digit][row]) {
        if (pixel == '#') {
          line += is_hinge ? "▀" : "█";
        } else {
          line += ' ';
        }
      }
      line += blank;
    }
    const auto surface = is_hinge ? hinge : (row < 3 ? top : bottom);
    face.push_back(text(std::move(line)) | color(row <= 3 ? ivory : silver) |
                   bgcolor(surface));
  }

  return vbox(
      {vbox(std::move(face)) | borderStyled(ROUNDED, selected ? amber : rim),
       text(std::move(label)) | hcenter |
           color(selected ? amber : amber_soft)});
}

Element CompactField(int value, char unit, bool selected) {
  const auto number = (value < 10 ? "0" : "") + std::to_string(value);
  return text(" " + number + unit + " ") | bold |
         color(selected ? amber : ivory) | bgcolor(selected ? top : bottom);
}

Element Shortcut(std::string key, std::string action) {
  return hbox({text(std::move(key)) | bold | color(ivory),
               text(" " + action) | color(muted)});
}

Element StatusLine(const Timer& timer) {
  switch (timer.status()) {
    case Status::Ready:
      if (timer.mode() == Mode::Countdown && timer.displayed().count() == 0) {
        return text("Régler une durée") | color(amber);
      }
      return text("Prêt") | color(muted);
    case Status::Running:
      return text("En cours") | color(ivory);
    case Status::Paused:
      return text("En pause") | color(muted);
    case Status::Finished:
      return text(timer.mode() == Mode::Countdown ? "Temps écoulé"
                                                  : "Limite atteinte") |
             bold | color(amber);
  }
  return text("");
}
}  // namespace

ftxui::Element RenderTimer(const Timer& timer, int selected, int width,
                           int height) {
  const bool countdown = timer.mode() == Mode::Countdown;
  const bool editable = countdown && timer.status() != Status::Running;
  const bool large = width >= 64 && height >= 21;
  const bool wide = width >= 60;

  auto modes = hbox({ModeTab("Compte à rebours", countdown), text(" "),
                     ModeTab("Chronomètre", !countdown)});

  Elements fields;
  for (int field = 0; field < 3; ++field) {
    if (field > 0) {
      fields.push_back(text(large ? "   " : " "));
    }
    const int value = FieldValue(timer.displayed(), field);
    const bool focused = editable && field == selected;
    fields.push_back(large ? Card(value, std::string(labels[field]), focused)
                           : CompactField(value, "hms"[field], focused));
  }

  std::string action = "Démarrer";
  if (timer.status() == Status::Running) {
    action = "Pause";
  } else if (timer.status() == Status::Paused) {
    action = "Reprendre";
  } else if (timer.status() == Status::Finished) {
    action = "Relancer";
  }

  auto play = Shortcut("Espace", action);
  auto reset = Shortcut("R", "Remettre à zéro");
  if (countdown) {
    reset = Shortcut("R", "Réinitialiser");
  }
  auto quit = Shortcut("Q", "Quitter");
  auto edit = editable ? hbox({Shortcut("← →", "Champ"), text("   "),
                               Shortcut("↑ ↓ / 0–9", "Durée")})
                       : text("");

  Elements content{modes | hcenter, StatusLine(timer) | hcenter};
  if (large) {
    content.push_back(text(""));
  }
  content.push_back(hbox(std::move(fields)) | hcenter);
  if (large) {
    content.push_back(text(""));
  }
  if (wide) {
    content.push_back(hbox({play, text("   "), reset, text("   "),
                            Shortcut("Tab", "Mode"), text("   "), quit}) |
                      hcenter);
  } else {
    content.push_back(hbox({play, text("   "), Shortcut("Tab", "Mode")}) |
                      hcenter);
    content.push_back(hbox({reset, text("   "), quit}) | hcenter);
  }
  content.push_back(edit | hcenter);
  return vbox(std::move(content)) | center | bgcolor(background);
}

}  // namespace minuteur
