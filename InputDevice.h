
#pragma once

#include <Windows.h>

#include <array>
#include <cstddef>

// нужен для ввода действий пользователя
class InputDevice {
 public:
  InputDevice() = default;

  void ProcessMessage(UINT message, WPARAM wParam, LPARAM lParam);

  bool IsKeyDown(int virtualKey) const;

  bool IsMouseButtonDown(int button) const;

  POINT GetMousePosition() const;

  void Reset();

 private:
  // состояние всех 256 виртуальных клавиш
  std::array<bool, 256> m_keys{};

  // кнопки мыши: 0 — левая, 1 — правая, 2 — средняя,
  // 3 — боковая x1, 4 — боковая x2
  // состояние кнопок мыши
  std::array<bool, 5> m_mouseButtons{};

  // текущая позиция курсора
  POINT m_mousePosition{};
};
