#include "timer.hpp"

#include <algorithm>

namespace minuteur {
using namespace std::chrono_literals;
using std::chrono::seconds;

Timer::Timer(Mode mode) : mode_(mode) {
  if (mode_ == Mode::Countdown) {
    SetPreset(5min);
  }
}

void Timer::Update(Clock::time_point now) {
  if (status_ != Status::Running) {
    return;
  }

  const auto elapsed = now - last_update_;
  last_update_ = now;
  if (mode_ == Mode::Countdown) {
    value_ = std::max(Clock::duration::zero(), value_ - elapsed);
    if (value_ == Clock::duration::zero()) {
      status_ = Status::Finished;
    }
  } else {
    value_ = std::min(Clock::duration(maximum), value_ + elapsed);
    if (value_ == maximum) {
      status_ = Status::Finished;
    }
  }
}

void Timer::Toggle(Clock::time_point now) {
  if (status_ == Status::Running) {
    Pause(now);
    return;
  }
  if (status_ == Status::Finished) {
    Reset();
  }
  if (mode_ == Mode::Countdown && value_ == Clock::duration::zero()) {
    return;
  }
  last_update_ = now;
  status_ = Status::Running;
}

void Timer::Pause(Clock::time_point now) {
  Update(now);
  if (status_ == Status::Running) {
    status_ = Status::Paused;
  }
}

void Timer::Reset() {
  value_ = preset_;
  status_ = Status::Ready;
}

void Timer::SetPreset(seconds duration) {
  preset_ = std::clamp(duration, 0s, maximum);
  Reset();
}

seconds Timer::displayed() const {
  return mode_ == Mode::Countdown ? std::chrono::ceil<seconds>(value_)
                                  : std::chrono::floor<seconds>(value_);
}

}  // namespace minuteur
