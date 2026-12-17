
#pragma once

#include <Windows.h>

#include <array>
#include <cstddef>

class InputDevice {
 public:
  InputDevice() = default;

  void ProcessMessage(UINT message, WPARAM wParam, LPARAM lParam);

  bool IsKeyDown(int virtualKey) const;

  bool IsMouseButtonDown(int button) const;

  POINT GetMousePosition() const;

  void Reset();

 private:
  std::array<bool, 256> m_keys{};

  // 0 = Left, 1 = Right, 2 = Middle,
  // 3 = X1, 4 = X2.
  std::array<bool, 5> m_mouseButtons{};

  POINT m_mousePosition{};
};
