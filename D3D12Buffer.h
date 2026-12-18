
#pragma once

#include <d3d12.h>
#include <wrl/client.h>

#include <cstddef>
// создание и хранение буфера
// видеокарте нужно предоставить данные через специальные ресурсы DirectX 12
class D3D12Buffer {
 public:
  D3D12Buffer() = default;
  ~D3D12Buffer() = default;

  // указатель на устройство, через которое создаЄм ресурс; указатель на список
  // графческих команд; указатель на данные, которые запишутс€ в буфер; размер
  bool Initialize(ID3D12Device* device, ID3D12GraphicsCommandList* commandList,
                  const void* data, size_t size);

  ID3D12Resource* GetResource() const;

 private:
  // ID3D12Resource Ч интерфейс ресурса DirectX 12
  // ComPtr Ч умный указатель, который автоматически управл€ет временем жизни
  // COM-объекта
  // COM (Component Object Model) Ч это бинарный стандарт Microsoft дл€ создани€
  // независимых от €зыка программных компонентов, которые могут
  // взаимодействовать друг с другом в Windows
  Microsoft::WRL::ComPtr<ID3D12Resource> m_buffer;
};
