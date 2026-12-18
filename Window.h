
#pragma once

#include <windows.h>

#include "InputDevice.h"

// отвечает за создание и управление окном приложени€ Windows
class Window {
 public:
  Window() = default;
  ~Window() = default;

  // HINSTANCE Ч это дескриптор экземпл€ра приложени€ Windows
  bool Create(HINSTANCE hInstance, int width, int height, const wchar_t* title);

  // определ€ет, в каком режиме показывать окно
  void Show(int nCmdShow);

  // возвращает HWND Ч дескриптор созданного окна
  // нужен, чтобы, например, другие части программы знали в какой части окна
  // отображать графику
  HWND GetHandle() const;

  InputDevice& GetInputDevice();

 private:
  // регистрирует класс окна
  bool RegisterWindowClass(HINSTANCE hInstance);

  // функци€, через которую Windows передаЄт приложению сообщени€
  // какому окну адресовано сообщение; тип сообщени€; доп данные сообщени€
  // LRESULT Ч тип результата обработки сообщени€
  // CALLBACK Ч соглашение о вызове функции, используемое Windows API
  static LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam,
                                     LPARAM lParam);

  LRESULT HandleMessage(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

 private:
  // m_hwnd Ч хранит дескриптор созданного окна
  // m_hInstance Ч хранит дескриптор экземпл€ра приложени€
  HWND m_hwnd = nullptr;
  HINSTANCE m_hInstance = nullptr;

  // создаЄт объект дл€ обработки клавиатуры и мыши
  InputDevice m_inputDevice;

  // им€ класса окна windows
  static constexpr wchar_t CLASS_NAME[] = L"GameWindowClass";
};
