
#pragma once

#include <Windows.h>
#include <d3d12.h>
#include <dxgi1_4.h>
#include <wrl/client.h>

#include <array>

class D3D12SwapChain {
 public:
  D3D12SwapChain() = default;
  ~D3D12SwapChain() = default;

  bool Initialize(ID3D12Device* device, ID3D12CommandQueue* commandQueue,
                  HWND windowHandle, UINT width, UINT height);

  void Present();

  UINT GetCurrentBackBufferIndex() const;

  IDXGISwapChain3* GetSwapChain() const;

  ID3D12Resource* GetCurrentBackBuffer() const;

  D3D12_CPU_DESCRIPTOR_HANDLE GetCurrentRTV() const;

 private:
  Microsoft::WRL::ComPtr<IDXGISwapChain3> m_swapChain;

  Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> m_rtvHeap;

  std::array<Microsoft::WRL::ComPtr<ID3D12Resource>, 2> m_backBuffers;

  static constexpr UINT m_bufferCount = 2;

  UINT m_rtvDescriptorSize = 0;
};
