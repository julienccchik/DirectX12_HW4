
#include "D3D12Buffer.h"

#include <cstring>

// создание буфера в загружаемой памяти и копирование в него данных
bool D3D12Buffer::Initialize(ID3D12Device* device,
                             ID3D12GraphicsCommandList* commandList,
                             const void* data, size_t size) {
  if (device == nullptr || commandList == nullptr || data == nullptr ||
      size == 0) {
    return false;
  }

  // описываем память, которую можно использовать
  // D3D12_HEAP_PROPERTIES — структура DirectX 12, которая описывает свойства
  // области памяти (Heap)
  // D3D12_HEAP_TYPE_UPLOAD означает, что Upload Heap — тип памяти,
  // в который процессор может записывать данные, а видеокарта может их читать
  D3D12_HEAP_PROPERTIES heapProperties = {};
  heapProperties.Type = D3D12_HEAP_TYPE_UPLOAD;
  heapProperties.CPUPageProperty = D3D12_CPU_PAGE_PROPERTY_UNKNOWN;
  heapProperties.MemoryPoolPreference = D3D12_MEMORY_POOL_UNKNOWN;
  heapProperties.CreationNodeMask = 1;
  heapProperties.VisibleNodeMask = 1;

  // создаём сам буфер нужного размера
  // D3D12_RESOURCE_DESC — структура DirectX 12, которая описывает ресурс
  D3D12_RESOURCE_DESC resourceDesc = {};
  resourceDesc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
  resourceDesc.Alignment = 0;
  resourceDesc.Width = size;
  resourceDesc.Height = 1;
  resourceDesc.DepthOrArraySize = 1;
  resourceDesc.MipLevels = 1;
  resourceDesc.Format = DXGI_FORMAT_UNKNOWN;
  resourceDesc.SampleDesc.Count = 1;
  resourceDesc.SampleDesc.Quality = 0;
  resourceDesc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
  resourceDesc.Flags = D3D12_RESOURCE_FLAG_NONE;

  // создание буфера
  HRESULT hr = device->CreateCommittedResource(
      &heapProperties, D3D12_HEAP_FLAG_NONE, &resourceDesc,
      D3D12_RESOURCE_STATE_GENERIC_READ, nullptr,
      IID_PPV_ARGS(m_buffer.GetAddressOf()));

  if (FAILED(hr)) {
    return false;
  }

  // отображаем буфер, копируем данные и сразу отменяем отображение
  void* mappedData = nullptr;

  D3D12_RANGE readRange = {0, 0};

  hr = m_buffer->Map(0, &readRange, &mappedData);

  if (FAILED(hr)) {
    return false;
  }

  memcpy(mappedData, data, size);

  m_buffer->Unmap(0, nullptr);

  return true;
}

// возврат указателя на ресурс буфера
ID3D12Resource* D3D12Buffer::GetResource() const { return m_buffer.Get(); }
