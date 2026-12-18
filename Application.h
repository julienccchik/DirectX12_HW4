
#pragma once

#include <windows.h>

#include "Cube.h"
#include "D3D12ConstantBuffer.h"
#include "D3D12DepthBuffer.h"
#include "D3D12Device.h"
#include "D3D12PipelineState.h"
#include "D3D12RootSignature.h"
#include "D3D12Shader.h"
#include "D3D12SwapChain.h"
#include "Scene.h"
#include "Timer.h"
#include "Window.h"

// выполн€ет роль центрального управл€ющего звена
class Application {
 public:
  // компил€тор самосто€тельно создаЄт стандартную реализацию этих функций
  Application() = default;
  ~Application() = default;

  // ф-ци€ инициализации
  // HINSTANCE - системный дескриптор, который используетс€ Windows API
  // nCmdShow - целое число, которое указывает, как показать окно при запуске
  bool Initialize(HINSTANCE hInstance, int nCmdShow);
  int Run();

 private:
  void Update();
  // непосредственно выполн€ет команды DirectX 12 дл€ отрисовки куба
  void Render();

 private:
  // размеры окна
  // Unsigned Integer
  // переменна€ принадлежит самому классу, а не отдельному объекту
  static constexpr UINT m_width = 1280;
  static constexpr UINT m_height = 720;

  // объекты окна и таймера
  Window m_window;
  Timer m_timer;

  // объекты графического устройства, вывод кадров и глубины
  D3D12Device m_graphicsDevice;
  D3D12SwapChain m_swapChain;
  D3D12DepthBuffer m_depthBuffer;

  // определ€ет доступ шейдеров к данным
  D3D12RootSignature m_rootSignature;
  D3D12Shader m_vertexShader;
  D3D12Shader m_pixelShader;
  D3D12PipelineState m_pipelineState;

  Cube m_cube;
  Scene m_scene;

  bool m_isRunning = true;
};
