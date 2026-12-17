
#include "Window.h"

bool Window::RegisterWindowClass(HINSTANCE hInstance) {
  WNDCLASSEXW wc = {};

  wc.cbSize = sizeof(WNDCLASSEXW);
  wc.lpfnWndProc = WindowProc;
  wc.hInstance = hInstance;
  wc.lpszClassName = CLASS_NAME;
  wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
  wc.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));

  if (RegisterClassExW(&wc)) {
    return true;
  }

  return GetLastError() == ERROR_CLASS_ALREADY_EXISTS;
}

bool Window::Create(HINSTANCE hInstance, int width, int height,
                    const wchar_t* title) {
  m_hInstance = hInstance;

  if (!RegisterWindowClass(hInstance)) {
    return false;
  }

  m_hwnd = CreateWindowExW(0, CLASS_NAME, title, WS_OVERLAPPEDWINDOW,
                           CW_USEDEFAULT, CW_USEDEFAULT, width, height, nullptr,
                           nullptr, hInstance, this);

  return m_hwnd != nullptr;
}

void Window::Show(int nCmdShow) {
  if (m_hwnd != nullptr) {
    ShowWindow(m_hwnd, nCmdShow);
    UpdateWindow(m_hwnd);
  }
}

HWND Window::GetHandle() const { return m_hwnd; }

InputDevice& Window::GetInputDevice() { return m_inputDevice; }

LRESULT CALLBACK Window::WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam,
                                    LPARAM lParam) {
  Window* window = nullptr;

  if (uMsg == WM_NCCREATE) {
    auto* createStruct = reinterpret_cast<CREATESTRUCTW*>(lParam);

    window = static_cast<Window*>(createStruct->lpCreateParams);

    window->m_hwnd = hwnd;

    SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(window));
  } else {
    window = reinterpret_cast<Window*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
  }

  if (window != nullptr) {
    return window->HandleMessage(hwnd, uMsg, wParam, lParam);
  }

  return DefWindowProcW(hwnd, uMsg, wParam, lParam);
}

LRESULT Window::HandleMessage(HWND hwnd, UINT uMsg, WPARAM wParam,
                              LPARAM lParam) {
  // Forward input messages to InputDevice.
  m_inputDevice.ProcessMessage(uMsg, wParam, lParam);

  switch (uMsg) {
    case WM_KILLFOCUS: {
      // Clear input states when the window loses focus.
      m_inputDevice.Reset();
      return 0;
    }

    case WM_XBUTTONDOWN:
    case WM_XBUTTONUP: {
      // Windows expects TRUE for X button messages.
      return TRUE;
    }

    case WM_DESTROY: {
      PostQuitMessage(0);
      return 0;
    }

    case WM_NCDESTROY: {
      SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);

      m_hwnd = nullptr;

      return DefWindowProcW(hwnd, uMsg, wParam, lParam);
    }

    default:
      return DefWindowProcW(hwnd, uMsg, wParam, lParam);
  }
}
