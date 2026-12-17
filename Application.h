
#pragma once

#include <windows.h>

#include "D3D12Device.h"
#include "D3D12SwapChain.h"
#include "Timer.h"
#include "Window.h"

class Application {
 public:
  Application() = default;
  ~Application() = default;

  bool Initialize(HINSTANCE hInstance, int nCmdShow);

  int Run();

 private:
  void Update();
  void Render();

 private:
  Window m_window;

  Timer m_timer;

  D3D12Device m_graphicsDevice;

  D3D12SwapChain m_swapChain;

  bool m_isRunning = true;
};
