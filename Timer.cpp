
#include "Timer.h"

void Timer::Reset() {
  const auto now = Clock::now();

  m_startTime = now;
  m_previousTime = now;

  m_deltaTime = 0.0;
  m_totalTime = 0.0;
}

void Timer::Tick() {
  const auto currentTime = Clock::now();

  m_deltaTime =
      std::chrono::duration<double>(currentTime - m_previousTime).count();

  m_totalTime =
      std::chrono::duration<double>(currentTime - m_startTime).count();

  m_previousTime = currentTime;
}

double Timer::GetDeltaTime() const { return m_deltaTime; }

double Timer::GetTotalTime() const { return m_totalTime; }
