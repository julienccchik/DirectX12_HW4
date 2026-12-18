
#include "Timer.h"

// сброс таймера и запуск отсчёта с текущего момента
void Timer::Reset() {
  const auto now = Clock::now();

  m_startTime = now;
  m_previousTime = now;

  m_deltaTime = 0.0;
  m_totalTime = 0.0;
}

// подсчёт времени, прошедшего с прошлого кадра и с запуска
void Timer::Tick() {
  const auto currentTime = Clock::now();

  m_deltaTime =
      std::chrono::duration<double>(currentTime - m_previousTime).count();

  m_totalTime =
      std::chrono::duration<double>(currentTime - m_startTime).count();

  m_previousTime = currentTime;
}

// время одного кадра в секундах
double Timer::GetDeltaTime() const { return m_deltaTime; }

// общее время работы приложения в секундах
double Timer::GetTotalTime() const { return m_totalTime; }
