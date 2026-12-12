#include <algorithm>
#include <chrono>
#include <fstream>
#include <optional>
#include <string>
#include <thread>

#include <ftxui/component/app.hpp>
#include <ftxui/component/component.hpp>
#include <ftxui/component/event.hpp>
#include <ftxui/component/loop.hpp>
#include <ftxui/screen/terminal.hpp>

#include "config.hpp"
#include "display.hpp"
#include "language.hpp"
#include "theme.hpp"
#include "timer.hpp"

namespace {
using ftxui::Event;
using namespace minuteur;

bool EditCountdown(const Event& event, Timer& timer, int& selected,
                   std::optional<int>& first_digit) {
  constexpr int field_count = units.size();
  if (event == Event::ArrowLeft || event == Event::ArrowRight) {
    const int step = event == Event::ArrowRight ? 1 : -1;
    selected = (selected + step + field_count) % field_count;
    first_digit.reset();
    return true;
  }

  const auto current = timer.displayed();
  const int previous = FieldValue(current, selected);
  const int field_size = field_sizes[selected];
  const auto set_field = [&](int value) {
    timer.SetPreset(current + (value - previous) * units[selected]);
  };

  if (event == Event::ArrowUp || event == Event::ArrowDown) {
    const int step = event == Event::ArrowUp ? 1 : -1;
    set_field((previous + step + field_size) % field_size);
    first_digit.reset();
    return true;
  }

  if (!event.is_character()) {
    return false;
  }
  const auto key = event.character();
  if (key.size() != 1 || key[0] < '0' || key[0] > '9') {
    return false;
  }

  const int digit = key[0] - '0';
  if (first_digit) {
    set_field(std::min(*first_digit * 10 + digit, field_size - 1));
    selected = (selected + 1) % field_count;
    first_digit.reset();
  } else {
    set_field(digit);
    first_digit = digit;
  }
  return true;
}

}

int main() {
  using namespace minuteur;
  using namespace std::chrono_literals;
  using ftxui::Event;

  Timer countdown(Mode::Countdown);
  Timer stopwatch(Mode::Stopwatch);
  Timer* active = &countdown;
  int selected = 1;
  std::optional<int> first_digit;
  const auto system_language = SystemLanguage();
  auto language = LoadLanguage();
  bool language_saved = true;

  const auto theme_directory = ConfigPath("themes");
  const auto theme_file = ConfigPath("theme");
  auto themes = LoadThemes(theme_directory);
  std::string saved_theme;
  std::getline(std::ifstream(theme_file), saved_theme);
  std::size_t theme = FindTheme(themes, saved_theme).value_or(0);
  bool theme_saved = true;

  auto screen = ftxui::App::Fullscreen();
  screen.TrackMouse(false);
  const auto renderer = ftxui::Renderer([&] {
    const auto size = ftxui::Terminal::Size();
    const auto effective_language =
        language == Language::Automatic ? system_language : language;
    return RenderTimer(*active, selected, TextFor(effective_language),
                       LanguageLabel(language, system_language), language_saved,
                       themes[theme], theme_saved, size);
  });

  const auto input = ftxui::CatchEvent(renderer, [&](Event event) {
    if (event == Event::Custom) {
      return true;
    }

    if (event == Event::Character('q') || event == Event::Escape) {
      screen.Exit();
      return true;
    }
    if (event == Event::Character('l') || event == Event::Character('L')) {
      language = NextLanguage(language);
      language_saved = SaveLanguage(language);
      return true;
    }
    if (event == Event::Character('t') || event == Event::Character('T')) {
      const auto current_name = themes[theme].name;
      themes = LoadThemes(theme_directory);
      const auto previous = FindTheme(themes, current_name);
      theme = previous ? (*previous + 1) % themes.size() : 0;
      theme_saved = SaveSetting(theme_file, themes[theme].name);
      return true;
    }
    if (event == Event::Tab || event == Event::TabReverse) {
      active->Pause(Timer::Clock::now());
      active = active == &countdown ? &stopwatch : &countdown;
      first_digit.reset();
      return true;
    }
    if (event == Event::Character(' ') || event == Event::Return) {
      active->Toggle(Timer::Clock::now());
      first_digit.reset();
      return true;
    }
    if (event == Event::Character('r')) {
      active->Reset();
      first_digit.reset();
      return true;
    }
    return active == &countdown && active->status() != Status::Running &&
           EditCountdown(event, countdown, selected, first_digit);
  });

  ftxui::Loop loop(&screen, input);
  const std::jthread refresh([&](std::stop_token stop) {
    while (!stop.stop_requested()) {
      std::this_thread::sleep_for(80ms);
      if (!stop.stop_requested()) {
        screen.Post([&] {
          const auto previous_value = active->displayed();
          const auto previous_status = active->status();
          active->Update(Timer::Clock::now());
          if (active->displayed() != previous_value ||
              active->status() != previous_status) {
            screen.PostEvent(Event::Custom);
          }
        });
      }
    }
  });
  loop.Run();
}
