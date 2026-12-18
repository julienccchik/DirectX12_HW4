
#include "Window.h"

// регистрация класса окна с оконной процедурой и курсором
bool Window::RegisterWindowClass(HINSTANCE hInstance) {
  WNDCLASSEXW wc = {};

  // как должно выглядеть наше окно и какую функцию вызывать при получении
  // сообщений
  // WNDCLASSEXW — структура Windows, содержащая настройки класса окна
  wc.cbSize = sizeof(WNDCLASSEXW);
  // указываем Windows, какую функцию вызывать при поступлении сообщений для
  // нашего окна
  wc.lpfnWndProc = WindowProc;
  wc.hInstance = hInstance;
  wc.lpszClassName = CLASS_NAME;
  // IDC_ARROW — идентификатор стандартного курсора-стрелки
  wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
  wc.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));

  if (RegisterClassExW(&wc)) {
    return true;
  }

  return GetLastError() == ERROR_CLASS_ALREADY_EXISTS;
}

// создание главного окна приложения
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

// показ окна пользователю
void Window::Show(int nCmdShow) {
  if (m_hwnd != nullptr) {
    ShowWindow(m_hwnd, nCmdShow);
    UpdateWindow(m_hwnd);
  }
}

// получение дескриптора окна
HWND Window::GetHandle() const { return m_hwnd; }

// доступ к устройству ввода окна
InputDevice& Window::GetInputDevice() { return m_inputDevice; }

// статическая оконная процедура, привязанная к окну
LRESULT CALLBACK Window::WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam,
                                    LPARAM lParam) {
  Window* window = nullptr;

  // при создании окна сохраняем указатель на объект окна
  if (uMsg == WM_NCCREATE) {
    auto* createStruct = reinterpret_cast<CREATESTRUCTW*>(lParam);

    window = static_cast<Window*>(createStruct->lpCreateParams);

    window->m_hwnd = hwnd;

    SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(window));
  } else {
    // в остальных сообщениях достаём указатель на объект окна
    window = reinterpret_cast<Window*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
  }

  if (window != nullptr) {
    return window->HandleMessage(hwnd, uMsg, wParam, lParam);
  }

  return DefWindowProcW(hwnd, uMsg, wParam, lParam);
}

// обработка сообщений окна
LRESULT Window::HandleMessage(HWND hwnd, UINT uMsg, WPARAM wParam,
                              LPARAM lParam) {
  // передаём сообщения в устройство ввода
  m_inputDevice.ProcessMessage(uMsg, wParam, lParam);

  switch (uMsg) {
    case WM_KILLFOCUS: {
      // сбрасываем состояние клавиш и кнопок при потере фокуса
      m_inputDevice.Reset();
      return 0;
    }

    case WM_XBUTTONDOWN:
    case WM_XBUTTONUP: {
      // windows требует вернуть true для боковых кнопок мыши
      return TRUE;
    }

    case WM_DESTROY: {
      // отправляем запрос на завершение цикла приложения
      PostQuitMessage(0);
      return 0;
    }

    case WM_NCDESTROY: {
      // очищаем сохранённый указатель на объект окна
      SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);

      m_hwnd = nullptr;

      return DefWindowProcW(hwnd, uMsg, wParam, lParam);
    }

    default:
      return DefWindowProcW(hwnd, uMsg, wParam, lParam);
  }
}
