
#pragma once

#include <d3d12.h>
#include <wrl/client.h>

// Root Signature — соглашение между нашим приложением и шейдерами
// когда шейдерам понадобятся данные, известно какие ресурсы им доступны и по
// каким номерам их искать
class D3D12RootSignature {
 public:
  D3D12RootSignature() = default;

  // функция, которая создаёт Root Signature.
  bool Initialize(ID3D12Device* device);

  ID3D12RootSignature* GetRootSignature() const;

 private:
  Microsoft::WRL::ComPtr<ID3D12RootSignature> m_rootSignature;
};
