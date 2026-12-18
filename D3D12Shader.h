
#pragma once

#include <d3d12.h>
#include <d3dcompiler.h>
#include <wrl/client.h>

// отвечает за компиляцию шейдеров HLSL в формат, понятный видеокарте
class D3D12Shader {
 public:
  bool Compile(const wchar_t* fileName, const char* entryPoint,
               const char* target);

  // показывает, где находится скомпилированный шейдер, и сколько он занимает
  D3D12_SHADER_BYTECODE GetBytecode() const;

 private:
  // переменная, в которой хранится результат компиляции шейдера
  Microsoft::WRL::ComPtr<ID3DBlob> m_shaderBlob;
};
