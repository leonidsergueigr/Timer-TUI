#pragma once

#include <array>
#include <chrono>

namespace minuteur {

enum class Mode { Countdown, Stopwatch };
enum class Status { Ready, Running, Paused, Finished };

inline constexpr std::array units{std::chrono::seconds{3600},
                                  std::chrono::seconds{60},
                                  std::chrono::seconds{1}};
inline constexpr std::array field_sizes{100, 60, 60};

inline int FieldValue(std::chrono::seconds value, int field) {
  return static_cast<int>(value / units[field]) % field_sizes[field];
}

class Timer {
 public:
  using Clock = std::chrono::steady_clock;
  static constexpr std::chrono::seconds maximum{99 * 3600 + 59 * 60 + 59};

  explicit Timer(Mode mode);

  void Update(Clock::time_point now);
  void Toggle(Clock::time_point now);
  void Pause(Clock::time_point now);
  void Reset();
  void SetPreset(std::chrono::seconds duration);

  Mode mode() const { return mode_; }
  Status status() const { return status_; }
  std::chrono::seconds displayed() const;

 private:
  Mode mode_;
  Status status_ = Status::Ready;
  std::chrono::seconds preset_{};
  Clock::duration value_{};
  Clock::time_point last_update_{};
};

}  // namespace minuteur
