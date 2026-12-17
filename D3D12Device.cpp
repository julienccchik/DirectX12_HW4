
#include "D3D12Device.h"

#pragma comment(lib, "d3d12.lib")
#pragma comment(lib, "dxgi.lib")

D3D12Device::~D3D12Device() {
  if (m_commandQueue && m_fence && m_fenceEvent != nullptr) {
    WaitForGPU();
  }

  if (m_fenceEvent != nullptr) {
    CloseHandle(m_fenceEvent);
    m_fenceEvent = nullptr;
  }
}

bool D3D12Device::Initialize() {
  HRESULT hr = S_OK;

  // 1. Create DirectX 12 Device.

  hr = D3D12CreateDevice(nullptr, D3D_FEATURE_LEVEL_11_0,
                         IID_PPV_ARGS(m_device.GetAddressOf()));

  if (FAILED(hr)) {
    return false;
  }

  // 2. Create Command Queue.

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

  // 3. Create Command Allocator.

  hr = m_device->CreateCommandAllocator(
      D3D12_COMMAND_LIST_TYPE_DIRECT,
      IID_PPV_ARGS(m_commandAllocator.GetAddressOf()));

  if (FAILED(hr)) {
    return false;
  }

  // 4. Create Command List.

  hr = m_device->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_DIRECT,
                                   m_commandAllocator.Get(), nullptr,
                                   IID_PPV_ARGS(m_commandList.GetAddressOf()));

  if (FAILED(hr)) {
    return false;
  }

  // Close Command List after creation.

  hr = m_commandList->Close();

  if (FAILED(hr)) {
    return false;
  }

  // 5. Create Fence.

  hr = m_device->CreateFence(0, D3D12_FENCE_FLAG_NONE,
                             IID_PPV_ARGS(m_fence.GetAddressOf()));

  if (FAILED(hr)) {
    return false;
  }

  // 6. Create Fence Event.

  m_fenceEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);

  if (m_fenceEvent == nullptr) {
    return false;
  }

  return true;
}

void D3D12Device::WaitForGPU() {
  if (!m_commandQueue || !m_fence || m_fenceEvent == nullptr) {
    return;
  }

  const UINT64 fenceToWaitFor = ++m_fenceValue;

  HRESULT hr = m_commandQueue->Signal(m_fence.Get(), fenceToWaitFor);

  if (FAILED(hr)) {
    return;
  }

  if (m_fence->GetCompletedValue() < fenceToWaitFor) {
    hr = m_fence->SetEventOnCompletion(fenceToWaitFor, m_fenceEvent);

    if (SUCCEEDED(hr)) {
      WaitForSingleObject(m_fenceEvent, INFINITE);
    }
  }
}

ID3D12Device* D3D12Device::GetDevice() const { return m_device.Get(); }

ID3D12CommandQueue* D3D12Device::GetCommandQueue() const {
  return m_commandQueue.Get();
}

ID3D12CommandAllocator* D3D12Device::GetCommandAllocator() const {
  return m_commandAllocator.Get();
}

ID3D12GraphicsCommandList* D3D12Device::GetCommandList() const {
  return m_commandList.Get();
}
