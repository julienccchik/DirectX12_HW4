
#include "Application.h"

// инициализация окна и всех компонентов directx 12
// HINSTANCE - системный дескриптор, который используется Windows API
// nCmdShow - целое число, которое указывает, как показать окно при запуске
// В DirectX 12 ресурс — это объект, который представляет данные, используемые
// видеокартой
bool Application::Initialize(HINSTANCE hInstance, int nCmdShow) {
  // создаём окно приложения
  if (!m_window.Create(hInstance, m_width, m_height,
                       L"DirectX 12 - Phong Lighting")) {
    MessageBoxW(nullptr, L"Failed to create window!", L"Error",
                MB_OK | MB_ICONERROR);
    return false;
  }

  // показываем окно на экране
  m_window.Show(nCmdShow);

  // создаём устройство directx 12, очередь команд и синхронизацию
  if (!m_graphicsDevice.Initialize()) {
    MessageBoxW(nullptr, L"Failed to initialize DirectX 12!", L"Error",
                MB_OK | MB_ICONERROR);
    return false;
  }

  // создаём цепочку обмена для вывода кадров в окно
  if (!m_swapChain.Initialize(m_graphicsDevice.GetDevice(),
                              m_graphicsDevice.GetCommandQueue(),
                              m_window.GetHandle(), m_width, m_height)) {
    MessageBoxW(nullptr, L"Failed to initialize Swap Chain!", L"Error",
                MB_OK | MB_ICONERROR);
    return false;
  }

  // создаём буфер глубины для корректного перекрытия поверхностей
  if (!m_depthBuffer.Initialize(m_graphicsDevice.GetDevice(), m_width,
                                m_height)) {
    MessageBoxW(nullptr, L"Failed to initialize Depth Buffer!", L"Error",
                MB_OK | MB_ICONERROR);
    return false;
  }

  // создаём корневую подпись, описывающую передачу констант в шейдеры
  if (!m_rootSignature.Initialize(m_graphicsDevice.GetDevice())) {
    MessageBoxW(nullptr, L"Failed to create Root Signature!", L"Error",
                MB_OK | MB_ICONERROR);
    return false;
  }

  // компилируем вершинный шейдер из файла hlsl
  if (!m_vertexShader.Compile(L"VertexShader.hlsl", "main", "vs_5_1")) {
    MessageBoxW(nullptr, L"Failed to compile Vertex Shader!", L"Shader Error",
                MB_OK | MB_ICONERROR);
    return false;
  }

  // компилируем пиксельный шейдер из файла hlsl
  if (!m_pixelShader.Compile(L"PixelShader.hlsl", "main", "ps_5_1")) {
    MessageBoxW(nullptr, L"Failed to compile Pixel Shader!", L"Shader Error",
                MB_OK | MB_ICONERROR);
    return false;
  }

  // собираем конвейер отрисовки из шейдеров, разметки вершин и состояний
  if (!m_pipelineState.Initialize(
          m_graphicsDevice.GetDevice(), m_rootSignature.GetRootSignature(),
          m_vertexShader.GetBytecode(), m_pixelShader.GetBytecode())) {
    MessageBoxW(nullptr, L"Failed to create Pipeline State!", L"Error",
                MB_OK | MB_ICONERROR);
    return false;
  }

  // загружаем в видеопамять вершины и индексы куба
  if (!m_cube.Initialize(m_graphicsDevice.GetDevice(),
                         m_graphicsDevice.GetCommandList())) {
    MessageBoxW(nullptr, L"Failed to initialize Cube!", L"Error",
                MB_OK | MB_ICONERROR);
    return false;
  }

  // настраиваем камеру, освещение и константные буферы сцены
  if (!m_scene.Initialize(m_graphicsDevice.GetDevice(),
                          static_cast<float>(m_width),
                          static_cast<float>(m_height))) {
    MessageBoxW(nullptr, L"Failed to initialize Scene!", L"Error",
                MB_OK | MB_ICONERROR);
    return false;
  }

  // запускаем отсчёт времени
  m_timer.Reset();

  return true;
}

// главный цикл обработки сообщений и отрисовки кадров
int Application::Run() {
  // MSG содержит информацию об одном сообщении Windows
  MSG msg = {};

  while (m_isRunning) {
    // разбираем все накопившиеся сообщения окна
    // &msg - адрес структуры, куда будет записано сообщение
    // nullptr — проверяем сообщения всех окон текущего потока
    // 0, 0 — не фильтруем сообщения по диапазону
    // PM_REMOVE — после получения удаляем сообщение из очереди
    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
      if (msg.message == WM_QUIT) {
        m_isRunning = false;
        break;
      }

      TranslateMessage(&msg);
      DispatchMessageW(&msg);
    }

    if (!m_isRunning) break;

    // обновляем время и состояние сцены, затем рисуем кадр
    m_timer.Tick();

    Update();
    Render();
  }

  return static_cast<int>(msg.wParam);
}

// обновление логики сцены перед отрисовкой
void Application::Update() { m_scene.Update(static_cast<float>(m_timer.GetDeltaTime())); }

// отрисовка одного кадра
void Application::Render() {
  // ждём завершения предыдущего кадра на gpu
  m_graphicsDevice.WaitForGPU();

  // получаем текущий задний буфер цепочки обмена
  ID3D12Resource* backBuffer = m_swapChain.GetCurrentBackBuffer();

  if (backBuffer == nullptr) return;

  // сбрасываем аллокатор команд для записи нового списка
  HRESULT hr = m_graphicsDevice.GetCommandAllocator()->Reset();

  if (FAILED(hr)) return;

  // сбрасываем список команд и привязываем к нему конвейер
  ID3D12GraphicsCommandList* commandList = m_graphicsDevice.GetCommandList();

  hr = commandList->Reset(m_graphicsDevice.GetCommandAllocator(),
                          m_pipelineState.GetPipelineState());

  if (FAILED(hr)) return;

  // переводим задний буфер из состояния показа в состояние цели рендера
  D3D12_RESOURCE_BARRIER barrier = {};
  barrier.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
  barrier.Transition.pResource = backBuffer;
  barrier.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
  barrier.Transition.StateBefore = D3D12_RESOURCE_STATE_PRESENT;
  barrier.Transition.StateAfter = D3D12_RESOURCE_STATE_RENDER_TARGET;

  commandList->ResourceBarrier(1, &barrier);

  // получаем дескрипторы цели рендера и буфера глубины
  D3D12_CPU_DESCRIPTOR_HANDLE rtv = m_swapChain.GetCurrentRTV();

  D3D12_CPU_DESCRIPTOR_HANDLE dsv = m_depthBuffer.GetDSV();

  // привязываем цель рендера и буфер глубины к этапу вывода
  commandList->OMSetRenderTargets(1, &rtv, FALSE, &dsv);

  // заливаем цель рендера фоновым цветом
  const float clearColor[] = {0.1f, 0.2f, 0.4f, 1.0f};

  commandList->ClearRenderTargetView(rtv, clearColor, 0, nullptr);

  // очищаем буфер глубины до максимального значения
  commandList->ClearDepthStencilView(dsv, D3D12_CLEAR_FLAG_DEPTH, 1.0f, 0, 0,
                                     nullptr);

  // задаём область просмотра во весь экран
  D3D12_VIEWPORT viewport = {};
  viewport.TopLeftX = 0.0f;
  viewport.TopLeftY = 0.0f;
  viewport.Width = static_cast<float>(m_width);
  viewport.Height = static_cast<float>(m_height);
  viewport.MinDepth = 0.0f;
  viewport.MaxDepth = 1.0f;

  commandList->RSSetViewports(1, &viewport);

  // за пределами области не рисуем пиксели
  D3D12_RECT scissorRect = {};
  scissorRect.left = 0;
  scissorRect.top = 0;
  scissorRect.right = m_width;
  scissorRect.bottom = m_height;

  commandList->RSSetScissorRects(1, &scissorRect);

  // привязываем корневую подпись
  commandList->SetGraphicsRootSignature(m_rootSignature.GetRootSignature());

  // передаём константные буферы сцены и освещения в шейдеры
  commandList->SetGraphicsRootConstantBufferView(0,
                                                 m_scene.GetSceneCBAddress());

  commandList->SetGraphicsRootConstantBufferView(
      1, m_scene.GetLightingCBAddress());

  // задаём конвейер отрисовки
  commandList->SetPipelineState(m_pipelineState.GetPipelineState());

  // рисуем треугольниками
  commandList->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

  // привязываем буфер вершин куба
  D3D12_VERTEX_BUFFER_VIEW vertexBufferView = m_cube.GetVertexBufferView();

  commandList->IASetVertexBuffers(0, 1, &vertexBufferView);

  // привязываем буфер индексов куба
  D3D12_INDEX_BUFFER_VIEW indexBufferView = m_cube.GetIndexBufferView();

  commandList->IASetIndexBuffer(&indexBufferView);

  // рисуем куб по индексам
  commandList->DrawIndexedInstanced(m_cube.GetIndexCount(), 1, 0, 0, 0);

  // переводим задний буфер обратно в состояние показа
  barrier.Transition.StateBefore = D3D12_RESOURCE_STATE_RENDER_TARGET;

  barrier.Transition.StateAfter = D3D12_RESOURCE_STATE_PRESENT;

  commandList->ResourceBarrier(1, &barrier);

  // закрываем список команд
  hr = commandList->Close();

  if (FAILED(hr)) return;

  // отправляем список команд в очередь на выполнение
  ID3D12CommandList* commandLists[] = {commandList};

  m_graphicsDevice.GetCommandQueue()->ExecuteCommandLists(1, commandLists);

  // показываем готовый кадр на экране
  m_swapChain.Present();
}
