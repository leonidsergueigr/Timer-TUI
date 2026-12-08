#include <algorithm>
#include <chrono>
#include <ftxui/component/app.hpp>
#include <ftxui/component/component.hpp>
#include <ftxui/component/event.hpp>
#include <ftxui/component/loop.hpp>
#include <ftxui/screen/terminal.hpp>
#include <thread>

#include "display.hpp"
#include "timer.hpp"

int main() {
  using namespace minuteur;
  using namespace std::chrono_literals;
  using ftxui::Event;

  Timer countdown(Mode::Countdown);
  Timer stopwatch(Mode::Stopwatch);
  Timer* active = &countdown;
  int selected = 1;
  int first_digit = -1;

  auto screen = ftxui::App::Fullscreen();
  screen.TrackMouse(false);
  const auto renderer = ftxui::Renderer([&] {
    const auto size = ftxui::Terminal::Size();
    return RenderTimer(*active, selected, size.dimx, size.dimy);
  });

  const auto input = ftxui::CatchEvent(renderer, [&](Event event) {
    if (event == Event::Custom) {
      return true;
    }

    const auto now = Timer::Clock::now();
    if (event == Event::Character('q') || event == Event::Escape) {
      screen.Exit();
      return true;
    }
    if (event == Event::Tab || event == Event::TabReverse) {
      active->Pause(now);
      active = active == &countdown ? &stopwatch : &countdown;
      first_digit = -1;
      return true;
    }
    if (event == Event::Character(' ') || event == Event::Return) {
      active->Toggle(now);
      first_digit = -1;
      return true;
    }
    if (event == Event::Character('r')) {
      active->Reset();
      first_digit = -1;
      return true;
    }
    if (active != &countdown || active->status() == Status::Running) {
      return false;
    }

    if (event == Event::ArrowLeft || event == Event::ArrowRight) {
      const int step = event == Event::ArrowRight ? 1 : -1;
      selected = (selected + step + 3) % 3;
      first_digit = -1;
      return true;
    }

    const auto current = countdown.displayed();
    const int previous = FieldValue(current, selected);
    const int field_size = field_sizes[selected];
    const auto set_field = [&](int value) {
      countdown.SetPreset(current + (value - previous) * units[selected]);
    };

    if (event == Event::ArrowUp || event == Event::ArrowDown) {
      const int step = event == Event::ArrowUp ? 1 : -1;
      set_field((previous + step + field_size) % field_size);
      first_digit = -1;
      return true;
    }
    if (event.is_character()) {
      const auto key = event.character();
      if (key.size() == 1 && key[0] >= '0' && key[0] <= '9') {
        const int digit = key[0] - '0';
        if (first_digit < 0) {
          first_digit = digit;
          set_field(digit);
        } else {
          set_field(std::min(first_digit * 10 + digit, field_size - 1));
          selected = (selected + 1) % 3;
          first_digit = -1;
        }
        return true;
      }
    }
    return false;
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
