
#pragma once

#include <d3d12.h>
#include <wrl/client.h>

// класс, который создаЄт и хранит состо€ние графического конвейера
// PSO (Pipeline State Object) Ч это объект, который хранит настройки
// графического конвейера DirectX 12
class D3D12PipelineState {
 public:
  D3D12PipelineState() = default;

  // Root Signature - какие ресурсы доступны шейдерам и как они передаютс€
  bool Initialize(ID3D12Device* device, ID3D12RootSignature* rootSignature,
                  const D3D12_SHADER_BYTECODE& vertexShader,
                  const D3D12_SHADER_BYTECODE& pixelShader);

  ID3D12PipelineState* GetPipelineState() const;

 private:
  Microsoft::WRL::ComPtr<ID3D12PipelineState> m_pipelineState;
};
