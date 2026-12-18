
#pragma once

#include <Windows.h>
#include <d3d12.h>
#include <wrl/client.h>
// создаёт и хранит основные объекты DirectX 12, с помощью которых видеокарта
// выполняет отрисовку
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
  // главное устройство DirectX 12
  // предоставляет возможность создавать графические ресурсы и объекты
  Microsoft::WRL::ComPtr<ID3D12Device> m_device;

  // очередь графических команд
  Microsoft::WRL::ComPtr<ID3D12CommandQueue> m_commandQueue;

  // выделяет и управляет памятью для записанных графических команд
  Microsoft::WRL::ComPtr<ID3D12CommandAllocator> m_commandAllocator;

  // список графческих команд
  Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList> m_commandList;

  // объект синхронизации между CPU и GPU
  Microsoft::WRL::ComPtr<ID3D12Fence> m_fence;

  HANDLE m_fenceEvent = nullptr;

  UINT64 m_fenceValue = 0;
};
