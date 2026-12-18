
#include "D3D12ConstantBuffer.h"

#include <cstring>

// при уничтожении отменяем отображение буфера в память
D3D12ConstantBuffer::~D3D12ConstantBuffer() {
  if (m_buffer && m_mappedData != nullptr) {
    m_buffer->Unmap(0, nullptr);
    m_mappedData = nullptr;
  }
}

// создание константного буфера в загружаемой памяти
bool D3D12ConstantBuffer::Initialize(ID3D12Device* device, size_t size) {
  if (device == nullptr || size == 0) {
    return false;
  }

  // размер константного буфера должен быть кратен 256 байтам
  const size_t alignedSize = (size + 255) & ~static_cast<size_t>(255);

  // // D3D12_HEAP_PROPERTIES — структура DirectX 12, которая описывает свойства
  // области памяти (Heap)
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
  resourceDesc.Width = alignedSize;
  resourceDesc.Height = 1;
  resourceDesc.DepthOrArraySize = 1;
  resourceDesc.MipLevels = 1;
  resourceDesc.Format = DXGI_FORMAT_UNKNOWN;
  resourceDesc.SampleDesc.Count = 1;
  resourceDesc.SampleDesc.Quality = 0;
  resourceDesc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
  resourceDesc.Flags = D3D12_RESOURCE_FLAG_NONE;

  // создаём буфер
  HRESULT hr = device->CreateCommittedResource(
      &heapProperties, D3D12_HEAP_FLAG_NONE, &resourceDesc,
      D3D12_RESOURCE_STATE_GENERIC_READ, nullptr,
      IID_PPV_ARGS(m_buffer.GetAddressOf()));

  if (FAILED(hr)) {
    return false;
  }

  // отображаем буфер в адресное пространство процесса для записи
  D3D12_RANGE readRange = {0, 0};

  hr = m_buffer->Map(0, &readRange, &m_mappedData);

  if (FAILED(hr)) {
    m_buffer.Reset();
    return false;
  }

  m_size = size;

  return true;
}

// копирование новых констант в отображённую память
void D3D12ConstantBuffer::Update(const void* data, size_t size) {
  if (m_mappedData == nullptr || data == nullptr || size == 0 ||
      size > m_size) {
    return;
  }

  memcpy(m_mappedData, data, size);
}

// адрес буфера в видеопамяти для шейдеров
D3D12_GPU_VIRTUAL_ADDRESS
D3D12ConstantBuffer::GetGPUVirtualAddress() const {
  if (!m_buffer) {
    return 0;
  }

  return m_buffer->GetGPUVirtualAddress();
}
