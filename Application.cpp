
#include "Application.h"

bool Application::Initialize(HINSTANCE hInstance, int nCmdShow) {
  // 1. Create Window.

  if (!m_window.Create(hInstance, 1280, 720, L"DirectX 12 Coursework")) {
    MessageBoxW(nullptr, L"Failed to create window!", L"Window Error",
                MB_OK | MB_ICONERROR);

    return false;
  }

  m_window.Show(nCmdShow);

  // 2. Initialize DirectX 12 Device.

  if (!m_graphicsDevice.Initialize()) {
    MessageBoxW(nullptr, L"Failed to initialize DirectX 12!",
                L"DirectX 12 Error", MB_OK | MB_ICONERROR);

    return false;
  }

  // 3. Initialize Swap Chain.

  if (!m_swapChain.Initialize(m_graphicsDevice.GetDevice(),
                              m_graphicsDevice.GetCommandQueue(),
                              m_window.GetHandle(), 1280, 720)) {
    MessageBoxW(nullptr, L"Failed to initialize Swap Chain!",
                L"DirectX 12 Error", MB_OK | MB_ICONERROR);

    return false;
  }

  // 4. Initialize Timer.

  m_timer.Reset();

  return true;
}

int Application::Run() {
  MSG msg = {};

  while (m_isRunning) {
    // Process Windows Messages.

    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
      if (msg.message == WM_QUIT) {
        m_isRunning = false;
        break;
      }

      TranslateMessage(&msg);
      DispatchMessageW(&msg);
    }

    if (!m_isRunning) {
      break;
    }

    // Update Timer.

    m_timer.Tick();

    // Update Game Logic.

    Update();

    // Render Frame.

    Render();
  }

  return static_cast<int>(msg.wParam);
}

void Application::Update() {
  const double deltaTime = m_timer.GetDeltaTime();

  // Game logic will be implemented here.

  (void)deltaTime;
}

void Application::Render() {
  // 1. Wait until the previous frame is finished.

  m_graphicsDevice.WaitForGPU();

  // 2. Get current Back Buffer.

  const UINT backBufferIndex = m_swapChain.GetCurrentBackBufferIndex();

  ID3D12Resource* backBuffer = m_swapChain.GetCurrentBackBuffer();

  if (backBuffer == nullptr) {
    return;
  }

  // 3. Reset Command Allocator and Command List.

  HRESULT hr = m_graphicsDevice.GetCommandAllocator()->Reset();

  if (FAILED(hr)) {
    return;
  }

  hr = m_graphicsDevice.GetCommandList()->Reset(
      m_graphicsDevice.GetCommandAllocator(), nullptr);

  if (FAILED(hr)) {
    return;
  }

  ID3D12GraphicsCommandList* commandList = m_graphicsDevice.GetCommandList();

  // 4. Transition Back Buffer:
  // PRESENT -> RENDER_TARGET.

  D3D12_RESOURCE_BARRIER barrier = {};

  barrier.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;

  barrier.Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;

  barrier.Transition.pResource = backBuffer;

  barrier.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;

  barrier.Transition.StateBefore = D3D12_RESOURCE_STATE_PRESENT;

  barrier.Transition.StateAfter = D3D12_RESOURCE_STATE_RENDER_TARGET;

  commandList->ResourceBarrier(1, &barrier);

  // 5. Get current RTV.

  D3D12_CPU_DESCRIPTOR_HANDLE rtv = m_swapChain.GetCurrentRTV();

  // 6. Set Render Target.

  commandList->OMSetRenderTargets(1, &rtv, FALSE, nullptr);

  // 7. Clear Back Buffer.

  const float clearColor[] = {0.1f, 0.2f, 0.4f, 1.0f};

  commandList->ClearRenderTargetView(rtv, clearColor, 0, nullptr);

  // 8. Transition Back Buffer:
  // RENDER_TARGET -> PRESENT.

  barrier.Transition.StateBefore = D3D12_RESOURCE_STATE_RENDER_TARGET;

  barrier.Transition.StateAfter = D3D12_RESOURCE_STATE_PRESENT;

  commandList->ResourceBarrier(1, &barrier);

  // 9. Close Command List.

  hr = commandList->Close();

  if (FAILED(hr)) {
    return;
  }

  // 10. Execute Command List.

  ID3D12CommandList* commandLists[] = {commandList};

  m_graphicsDevice.GetCommandQueue()->ExecuteCommandLists(1, commandLists);

  // 11. Present the frame.

  m_swapChain.Present();
}
