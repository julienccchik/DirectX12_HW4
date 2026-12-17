
#pragma once

#include <windows.h>

#include "InputDevice.h"

class Window {
 public:
  Window() = default;
  ~Window() = default;

  bool Create(HINSTANCE hInstance, int width, int height, const wchar_t* title);

  void Show(int nCmdShow);

  HWND GetHandle() const;

  InputDevice& GetInputDevice();

 private:
  bool RegisterWindowClass(HINSTANCE hInstance);

  static LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam,
                                     LPARAM lParam);

  LRESULT HandleMessage(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

 private:
  HWND m_hwnd = nullptr;
  HINSTANCE m_hInstance = nullptr;

  InputDevice m_inputDevice;

  static constexpr wchar_t CLASS_NAME[] = L"GameWindowClass";
};
