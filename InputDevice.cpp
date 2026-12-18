
#include "InputDevice.h"

#include <Windowsx.h>

// разбор сообщений windows и обновление состояния клавиш и мыши
void InputDevice::ProcessMessage(UINT message, WPARAM wParam, LPARAM lParam) {
  switch (message) {
    // нажатие клавиши
    case WM_KEYDOWN:
    case WM_SYSKEYDOWN:
      if (wParam < m_keys.size()) {
        m_keys[static_cast<std::size_t>(wParam)] = true;
      }
      break;

    // отпускание клавиши
    case WM_KEYUP:
    case WM_SYSKEYUP:
      if (wParam < m_keys.size()) {
        m_keys[static_cast<std::size_t>(wParam)] = false;
      }
      break;

    // перемещение мыши
    case WM_MOUSEMOVE:
      m_mousePosition.x = GET_X_LPARAM(lParam);
      m_mousePosition.y = GET_Y_LPARAM(lParam);
      break;

    // левая кнопка мыши
    case WM_LBUTTONDOWN:
      m_mouseButtons[0] = true;
      break;

    case WM_LBUTTONUP:
      m_mouseButtons[0] = false;
      break;

    // правая кнопка мыши
    case WM_RBUTTONDOWN:
      m_mouseButtons[1] = true;
      break;

    case WM_RBUTTONUP:
      m_mouseButtons[1] = false;
      break;

    // средняя кнопка мыши
    case WM_MBUTTONDOWN:
      m_mouseButtons[2] = true;
      break;

    case WM_MBUTTONUP:
      m_mouseButtons[2] = false;
      break;

    // боковые кнопки мыши
    case WM_XBUTTONDOWN:
    case WM_XBUTTONUP: {
      int button = -1;

      if (GET_XBUTTON_WPARAM(wParam) == XBUTTON1) {
        button = 3;
      } else if (GET_XBUTTON_WPARAM(wParam) == XBUTTON2) {
        button = 4;
      }

      if (button != -1) {
        m_mouseButtons[button] = (message == WM_XBUTTONDOWN);
      }

      break;
    }

    default:
      break;
  }
}

// проверка, нажата ли клавиша по её виртуальному коду
bool InputDevice::IsKeyDown(int virtualKey) const {
  if (virtualKey < 0 || virtualKey >= static_cast<int>(m_keys.size())) {
    return false;
  }

  return m_keys[static_cast<std::size_t>(virtualKey)];
}

// проверка, нажата ли кнопка мыши
bool InputDevice::IsMouseButtonDown(int button) const {
  if (button < 0 || button >= static_cast<int>(m_mouseButtons.size())) {
    return false;
  }

  return m_mouseButtons[static_cast<std::size_t>(button)];
}

// текущая позиция курсора мыши
POINT InputDevice::GetMousePosition() const { return m_mousePosition; }

// сброс всего состояния ввода
void InputDevice::Reset() {
  m_keys.fill(false);
  m_mouseButtons.fill(false);
  m_mousePosition = {};
}
