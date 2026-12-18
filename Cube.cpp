
#include "Cube.h"

// загрузка геометрии куба в видеопамять
bool Cube::Initialize(ID3D12Device* device,
                      ID3D12GraphicsCommandList* commandList) {
  // создаём буфер с вершинами куба
  if (!m_vertexBuffer.Initialize(device, commandList, m_vertices.data(),
                                 sizeof(m_vertices))) {
    return false;
  }

  // создаём буфер с индексами треугольников
  if (!m_indexBuffer.Initialize(device, commandList, m_indices.data(),
                                sizeof(m_indices))) {
    return false;
  }

  return true;
}

// описание буфера вершин для привязки к конвейеру
// сообщает DirectX 12, где лежат вершины и как их читать
D3D12_VERTEX_BUFFER_VIEW Cube::GetVertexBufferView() const {
  D3D12_VERTEX_BUFFER_VIEW view = {};

  // указываем адрес буффера в памяти
  view.BufferLocation = m_vertexBuffer.GetResource()->GetGPUVirtualAddress();

  // получаем размер буфера, вершина занимает 24 байта
  view.SizeInBytes = sizeof(m_vertices);
  // сколько занимает одна вершина
  view.StrideInBytes = sizeof(Vertex);

  return view;
}

// описание буфера индексов для привязки к конвейеру
D3D12_INDEX_BUFFER_VIEW Cube::GetIndexBufferView() const {
  D3D12_INDEX_BUFFER_VIEW view = {};

  view.BufferLocation = m_indexBuffer.GetResource()->GetGPUVirtualAddress();

  view.SizeInBytes = sizeof(m_indices);
  // формат индексов
  view.Format = DXGI_FORMAT_R32_UINT;

  return view;
}

// количество индексов для отрисовки куба
uint32_t Cube::GetIndexCount() const {
  return static_cast<uint32_t>(m_indices.size());
}
