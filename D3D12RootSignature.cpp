
#include "D3D12RootSignature.h"

#include <d3d12.h>
#include <d3dcompiler.h>

#include <vector>

#pragma comment(lib, "d3d12.lib")
#pragma comment(lib, "d3dcompiler.lib")

// создание RootSignature с двумя константными буферами
bool D3D12RootSignature::Initialize(ID3D12Device* device) {
  if (device == nullptr) {
    return false;
  }

  // описываем два корневых параметра для константных буферов
  D3D12_ROOT_PARAMETER rootParameters[2] = {};

  // регистры определяют, где шейдер ожидает данные
  // константы сцены соответствуют регистру b0
  // когда шейдеру нужны матрицы, он обращается к b0, когда нужны параметры
  // освещения — к b1
  rootParameters[0].ParameterType = D3D12_ROOT_PARAMETER_TYPE_CBV;

  rootParameters[0].Descriptor.ShaderRegister = 0;
  rootParameters[0].Descriptor.RegisterSpace = 0;
  rootParameters[0].ShaderVisibility = D3D12_SHADER_VISIBILITY_ALL;

  // константы освещения соответствуют регистру b1
  rootParameters[1].ParameterType = D3D12_ROOT_PARAMETER_TYPE_CBV;

  rootParameters[1].Descriptor.ShaderRegister = 1;
  rootParameters[1].Descriptor.RegisterSpace = 0;
  rootParameters[1].ShaderVisibility = D3D12_SHADER_VISIBILITY_ALL;

  // заполняем описание RootSignature
  D3D12_ROOT_SIGNATURE_DESC rootSignatureDesc = {};

  rootSignatureDesc.NumParameters = 2;
  rootSignatureDesc.pParameters = rootParameters;
  rootSignatureDesc.NumStaticSamplers = 0;
  rootSignatureDesc.pStaticSamplers = nullptr;

  rootSignatureDesc.Flags =
      D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT;

  // сериализация превращает описание Root Signature в формат, понятный DirectX
  // 12 для создания объекта
  // сериализуем описание в двоичный формат
  Microsoft::WRL::ComPtr<ID3DBlob> signatureBlob;
  Microsoft::WRL::ComPtr<ID3DBlob> errorBlob;

  HRESULT hr = D3D12SerializeRootSignature(
      &rootSignatureDesc, D3D_ROOT_SIGNATURE_VERSION_1,
      signatureBlob.GetAddressOf(), errorBlob.GetAddressOf());

  if (FAILED(hr)) {
    if (errorBlob) {
      OutputDebugStringA(
          static_cast<const char*>(errorBlob->GetBufferPointer()));
    }

    return false;
  }

  // создаём RootSignature на основе сериализованных данных
  hr = device->CreateRootSignature(
      0, signatureBlob->GetBufferPointer(), signatureBlob->GetBufferSize(),
      IID_PPV_ARGS(m_rootSignature.GetAddressOf()));

  return SUCCEEDED(hr);
}

// возврат указателя на RootSignature
ID3D12RootSignature* D3D12RootSignature::GetRootSignature() const {
  return m_rootSignature.Get();
}
