
#include "D3D12DepthBuffer.h"

// создание ресурса глубины
bool D3D12DepthBuffer::Initialize(ID3D12Device* device, UINT width,
                                  UINT height) {
  if (device == nullptr || width == 0 || height == 0) {
    return false;
  }

  // создаём кучу дескрипторов для представления глубины
  // heapDesc — это переменная, которая хранит описание кучи дескрипторов
  // дескриптор - идентификатор, по которому система обращается к ресурсу
  // DSV означает Depth Stencil View — представление буфера глубины и трафарета
  D3D12_DESCRIPTOR_HEAP_DESC heapDesc = {};
  heapDesc.NumDescriptors = 1;
  heapDesc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_DSV;
  heapDesc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_NONE;

  HRESULT hr = device->CreateDescriptorHeap(
      &heapDesc, IID_PPV_ARGS(m_dsvHeap.GetAddressOf()));

  if (FAILED(hr)) {
    return false;
  }

  // создаём двумерную текстуру под буфер глубины
  // буфер глубины должен содержать отдельное значение глубины для каждой
  // позиции изображения
  D3D12_HEAP_PROPERTIES heapProperties = {};
  heapProperties.Type = D3D12_HEAP_TYPE_DEFAULT;
  heapProperties.CreationNodeMask = 1;
  heapProperties.VisibleNodeMask = 1;

  D3D12_RESOURCE_DESC resourceDesc = {};
  resourceDesc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
  resourceDesc.Width = width;
  resourceDesc.Height = height;
  resourceDesc.DepthOrArraySize = 1;
  resourceDesc.MipLevels = 1;
  resourceDesc.Format = DXGI_FORMAT_D32_FLOAT;
  resourceDesc.SampleDesc.Count = 1;
  resourceDesc.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;
  resourceDesc.Flags = D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL;

  // задаём значение очистки буфера глубины
  D3D12_CLEAR_VALUE clearValue = {};
  clearValue.Format = DXGI_FORMAT_D32_FLOAT;
  clearValue.DepthStencil.Depth = 1.0f;
  clearValue.DepthStencil.Stencil = 0;

  hr = device->CreateCommittedResource(
      &heapProperties, D3D12_HEAP_FLAG_NONE, &resourceDesc,
      D3D12_RESOURCE_STATE_DEPTH_WRITE, &clearValue,
      IID_PPV_ARGS(m_depthBuffer.GetAddressOf()));

  if (FAILED(hr)) {
    return false;
  }

  // создаём представление буфера глубины
  // представление - описание, как именно используется ресурс
  D3D12_DEPTH_STENCIL_VIEW_DESC dsvDesc = {};
  dsvDesc.Format = DXGI_FORMAT_D32_FLOAT;
  dsvDesc.ViewDimension = D3D12_DSV_DIMENSION_TEXTURE2D;
  dsvDesc.Flags = D3D12_DSV_FLAG_NONE;

  device->CreateDepthStencilView(
      m_depthBuffer.Get(), &dsvDesc,
      m_dsvHeap->GetCPUDescriptorHandleForHeapStart());

  return true;
}

// дескриптор представления буфера глубины
D3D12_CPU_DESCRIPTOR_HANDLE D3D12DepthBuffer::GetDSV() const {
  if (!m_dsvHeap) {
    return {};
  }

  return m_dsvHeap->GetCPUDescriptorHandleForHeapStart();
}
