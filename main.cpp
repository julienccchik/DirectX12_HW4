
#include <windows.h>

#include "Window.h"

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                    PWSTR pCmdLine, int nCmdShow) {
  Window window;

  if (!window.Create(hInstance, 1280, 720, L"Game")) {
    MessageBoxW(nullptr, L"Failed to create window!", L"Error",
                MB_OK | MB_ICONERROR);

    return -1;
  }

  window.Show(nCmdShow);

  MSG msg = {};

  while (true) {
    BOOL result = GetMessageW(&msg, nullptr, 0, 0);

    if (result == 0) {
      break;
    }

    if (result == -1) {
      return -1;
    }

    TranslateMessage(&msg);
    DispatchMessageW(&msg);
  }

  return static_cast<int>(msg.wParam);
}
