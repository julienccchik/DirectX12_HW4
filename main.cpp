
#include <windows.h>

#include "Application.h"

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                    PWSTR pCmdLine, int nCmdShow) {
  Application application;

  if (!application.Initialize(hInstance, nCmdShow)) {
    return -1;
  }

  return application.Run();
}
