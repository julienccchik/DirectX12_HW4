
#include "D3D12Shader.h"

#include <Windows.h>

#pragma comment(lib, "d3dcompiler.lib")

// компиляция шейдера из файла hlsl в байт-код
bool D3D12Shader::Compile(const wchar_t* fileName, const char* entryPoint,
                          const char* target) {
  if (fileName == nullptr || entryPoint == nullptr || target == nullptr) {
    return false;
  }

  Microsoft::WRL::ComPtr<ID3DBlob> errorBlob;

  // включаем строгую проверку и отладочные флаги в debug-сборке
  // говорит компилятору DirectX, насколько строго проверять код и какие
  // дополнительные возможности включить при отладке
  UINT compileFlags = D3DCOMPILE_ENABLE_STRICTNESS;

#ifdef _DEBUG
  compileFlags |= D3DCOMPILE_DEBUG;
  // отключаем оптимизацию
  compileFlags |= D3DCOMPILE_SKIP_OPTIMIZATION;
#endif

  HRESULT hr = D3DCompileFromFile(
      fileName, nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE, entryPoint, target,
      compileFlags, 0, m_shaderBlob.GetAddressOf(), errorBlob.GetAddressOf());

  // при ошибке выводим текст сообщения компилятора в отладку
  if (FAILED(hr)) {
    if (errorBlob) {
      OutputDebugStringA(
          static_cast<const char*>(errorBlob->GetBufferPointer()));
    }

    return false;
  }

  return true;
}

// получение байт-кода шейдера для конвейера
D3D12_SHADER_BYTECODE D3D12Shader::GetBytecode() const {
  D3D12_SHADER_BYTECODE bytecode = {};

  if (m_shaderBlob) {
    bytecode.pShaderBytecode = m_shaderBlob->GetBufferPointer();

    bytecode.BytecodeLength = m_shaderBlob->GetBufferSize();
  }

  return bytecode;
}
