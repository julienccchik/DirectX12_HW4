
#pragma once

#include <d3d12.h>
#include <wrl/client.h>

// буфер глубины, чтобы понимать, какие поверхности куба находятся ближе к
// камере, а какие дальше
class D3D12DepthBuffer {
 public:
  bool Initialize(ID3D12Device* device, UINT width, UINT height);

  // специальное описание, которое сообщает DirectX, как использовать ресурс в
  // качестве буфера глубины и трафарета
  D3D12_CPU_DESCRIPTOR_HANDLE GetDSV() const;

 private:
  Microsoft::WRL::ComPtr<ID3D12Resource> m_depthBuffer;

  Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> m_dsvHeap;
};
