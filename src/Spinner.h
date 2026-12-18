#pragma once

#include <chrono>
#include <RProgress.h>

const int PROGRESS_TICK = 131072; // 2^17

class Spinner {
  using Clock = std::chrono::steady_clock;

  bool progress_;
  Clock::time_point start_;
  bool started_ = false;
  RProgress::RProgress pb_;

public:
  Spinner(bool progress = true):
  progress_(progress),
  start_(Clock::now())
  {
    if (progress_) {
      pb_ = RProgress::RProgress(":spin");
      // Clearing more than one column can wrap the spinner output.
      pb_.set_width(1);
      pb_.set_total(1);
      pb_.set_show_after(0);
    }
  }

  void spin() {
    // RProgress always draws its first tick.
    if (!progress_ || (!started_ && Clock::now() - start_ < std::chrono::seconds(2))) {
      return;
    }
    pb_.update(0.5);
    started_ = true;
  }

  ~Spinner() {
    if (started_) {
      pb_.update(1);
    }
  }
};
