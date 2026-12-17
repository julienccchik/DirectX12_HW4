
#pragma once

#include <Windows.h>
#include <d3d12.h>
#include <wrl/client.h>

class D3D12Device {
 public:
  D3D12Device() = default;
  ~D3D12Device();

  bool Initialize();

  void WaitForGPU();

  ID3D12Device* GetDevice() const;

  ID3D12CommandQueue* GetCommandQueue() const;

  ID3D12CommandAllocator* GetCommandAllocator() const;

  ID3D12GraphicsCommandList* GetCommandList() const;

 private:
  Microsoft::WRL::ComPtr<ID3D12Device> m_device;

  Microsoft::WRL::ComPtr<ID3D12CommandQueue> m_commandQueue;

  Microsoft::WRL::ComPtr<ID3D12CommandAllocator> m_commandAllocator;

  Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList> m_commandList;

  Microsoft::WRL::ComPtr<ID3D12Fence> m_fence;

  HANDLE m_fenceEvent = nullptr;

  UINT64 m_fenceValue = 0;
};
