
#include "D3D12Device.h"

#pragma comment(lib, "d3d12.lib")
#pragma comment(lib, "dxgi.lib")

// перед уничтожением ждём завершения всех команд на gpu и освобождаем событие
D3D12Device::~D3D12Device() {
  if (m_commandQueue && m_fence && m_fenceEvent != nullptr) {
    WaitForGPU();
  }

  if (m_fenceEvent != nullptr) {
    CloseHandle(m_fenceEvent);
    m_fenceEvent = nullptr;
  }
}

// создание устройства, очереди команд, аллокатора, списка команд и
// синхронизации
bool D3D12Device::Initialize() {
  HRESULT hr = S_OK;

  // создаём устройство directx 12 с минимальным уровнем возможностей 11.0
  hr = D3D12CreateDevice(nullptr, D3D_FEATURE_LEVEL_11_0,
                         // специальный макрос Microsoft
                         IID_PPV_ARGS(m_device.GetAddressOf()));

  if (FAILED(hr)) {
    return false;
  }

  // создаём очередь команд для графики и копирования
  D3D12_COMMAND_QUEUE_DESC queueDesc = {};

  queueDesc.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
  queueDesc.Priority = D3D12_COMMAND_QUEUE_PRIORITY_NORMAL;
  queueDesc.Flags = D3D12_COMMAND_QUEUE_FLAG_NONE;
  queueDesc.NodeMask = 0;

  hr = m_device->CreateCommandQueue(
      &queueDesc, IID_PPV_ARGS(m_commandQueue.GetAddressOf()));

  if (FAILED(hr)) {
    return false;
  }

  // создаём аллокатор памяти для списков команд
  hr = m_device->CreateCommandAllocator(
      D3D12_COMMAND_LIST_TYPE_DIRECT,
      IID_PPV_ARGS(m_commandAllocator.GetAddressOf()));

  if (FAILED(hr)) {
    return false;
  }

  // создаём список команд, в который записываются команды отрисовки
  hr = m_device->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_DIRECT,
                                   m_commandAllocator.Get(), nullptr,
                                   IID_PPV_ARGS(m_commandList.GetAddressOf()));

  if (FAILED(hr)) {
    return false;
  }

  // сразу закрываем список команд после создания
  hr = m_commandList->Close();

  if (FAILED(hr)) {
    return false;
  }

  // синхронизация процессора и видеокарты
  hr = m_device->CreateFence(0, D3D12_FENCE_FLAG_NONE,
                             IID_PPV_ARGS(m_fence.GetAddressOf()));

  if (FAILED(hr)) {
    return false;
  }

  // создаём событие, которое fence устанавливает по завершении команд
  m_fenceEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);

  if (m_fenceEvent == nullptr) {
    return false;
  }

  return true;
}

// ожидание полного завершения всех отправленных команд на gpu
void D3D12Device::WaitForGPU() {
  if (!m_commandQueue || !m_fence || m_fenceEvent == nullptr) {
    return;
  }

  // ставим в очередь сигнал забора с новым значением
  const UINT64 fenceToWaitFor = ++m_fenceValue;

  HRESULT hr = m_commandQueue->Signal(m_fence.Get(), fenceToWaitFor);

  if (FAILED(hr)) {
    return;
  }

  // если gpu ещё не дошёл до нужного значения, ждём события
  if (m_fence->GetCompletedValue() < fenceToWaitFor) {
    hr = m_fence->SetEventOnCompletion(fenceToWaitFor, m_fenceEvent);

    if (SUCCEEDED(hr)) {
      WaitForSingleObject(m_fenceEvent, INFINITE);
    }
  }
}

// возврат указателя на устройство directx 12
ID3D12Device* D3D12Device::GetDevice() const { return m_device.Get(); }

// возврат указателя на очередь команд
ID3D12CommandQueue* D3D12Device::GetCommandQueue() const {
  return m_commandQueue.Get();
}

// возврат указателя на аллокатор команд
ID3D12CommandAllocator* D3D12Device::GetCommandAllocator() const {
  return m_commandAllocator.Get();
}

// возврат указателя на список команд
ID3D12GraphicsCommandList* D3D12Device::GetCommandList() const {
  return m_commandList.Get();
}
