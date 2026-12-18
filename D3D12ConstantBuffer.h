
#pragma once

#include <d3d12.h>
#include <wrl/client.h>

#include <cstddef>

// буфер констант
// хранятся значения необходимые шейдерам во время отрисовки
class D3D12ConstantBuffer {
 public:
  D3D12ConstantBuffer() = default;
  ~D3D12ConstantBuffer();

  // запрет копирования
  D3D12ConstantBuffer(const D3D12ConstantBuffer&) = delete;
  D3D12ConstantBuffer& operator=(const D3D12ConstantBuffer&) = delete;

  bool Initialize(ID3D12Device* device, size_t size);

  void Update(const void* data, size_t size);

  // возвращает GPU-виртуальный адрес буфера
  D3D12_GPU_VIRTUAL_ADDRESS GetGPUVirtualAddress() const;

 private:
  Microsoft::WRL::ComPtr<ID3D12Resource> m_buffer;

  // указатель на отображённую в адресное пространство CPU память буфера
  void* m_mappedData = nullptr;

  size_t m_size = 0;
};
