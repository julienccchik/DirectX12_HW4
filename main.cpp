
#include <windows.h>

#include "Application.h"

// точка входа в приложение windows
int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                    PWSTR pCmdLine, int nCmdShow) {
  Application application;

  // создаём окно и инициализируем всю графику
  if (!application.Initialize(hInstance, nCmdShow)) {
    return -1;
  }

  // запускаем главный цикл приложения
  return application.Run();
}
