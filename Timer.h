
#pragma once

#include <chrono>

class Timer {
 public:
  Timer() = default;

  void Reset();
  void Tick();

  double GetDeltaTime() const;
  double GetTotalTime() const;

 private:
  using Clock = std::chrono::steady_clock;

  Clock::time_point m_startTime{};
  Clock::time_point m_previousTime{};

  double m_deltaTime = 0.0;
  double m_totalTime = 0.0;
};
