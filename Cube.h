
#pragma once

#include <DirectXMath.h>

#include <array>
#include <cstdint>

#include "D3D12Buffer.h"

// вершина куба: позиция и нормаль
struct Vertex {
  DirectX::XMFLOAT3 position;
  DirectX::XMFLOAT3 normal;
};

class Cube {
 public:
  Cube() = default;

  bool Initialize(
      // Device - это основной объект, через который приложение взаимодействует
      // с графическим оборудованием
      // ID3D12GraphicsCommandList - список графических команд, которые
      // приложение записывает для последующего выполнения видеокартой
      ID3D12Device* device, ID3D12GraphicsCommandList* commandList);

  // D3D12_VERTEX_BUFFER_VIEW — структура DirectX 12, которая описывает, где
  // находится буфер вершин и как его читать
  D3D12_VERTEX_BUFFER_VIEW GetVertexBufferView() const;
  D3D12_INDEX_BUFFER_VIEW GetIndexBufferView() const;

  uint32_t GetIndexCount() const;

 private:
  std::array<Vertex, 24> m_vertices = {
      // передняя грань (+z)
      Vertex{{-1, -1, 1}, {0, 0, 1}}, Vertex{{-1, 1, 1}, {0, 0, 1}},
      Vertex{{1, 1, 1}, {0, 0, 1}}, Vertex{{1, -1, 1}, {0, 0, 1}},

      // задняя грань (-z)
      Vertex{{1, -1, -1}, {0, 0, -1}}, Vertex{{1, 1, -1}, {0, 0, -1}},
      Vertex{{-1, 1, -1}, {0, 0, -1}}, Vertex{{-1, -1, -1}, {0, 0, -1}},

      // левая грань (-x)
      Vertex{{-1, -1, -1}, {-1, 0, 0}}, Vertex{{-1, 1, -1}, {-1, 0, 0}},
      Vertex{{-1, 1, 1}, {-1, 0, 0}}, Vertex{{-1, -1, 1}, {-1, 0, 0}},

      // правая грань (+x)
      Vertex{{1, -1, 1}, {1, 0, 0}}, Vertex{{1, 1, 1}, {1, 0, 0}},
      Vertex{{1, 1, -1}, {1, 0, 0}}, Vertex{{1, -1, -1}, {1, 0, 0}},

      // верхняя грань (+y)
      Vertex{{-1, 1, 1}, {0, 1, 0}}, Vertex{{-1, 1, -1}, {0, 1, 0}},
      Vertex{{1, 1, -1}, {0, 1, 0}}, Vertex{{1, 1, 1}, {0, 1, 0}},

      // нижняя грань (-y)
      Vertex{{-1, -1, -1}, {0, -1, 0}}, Vertex{{-1, -1, 1}, {0, -1, 0}},
      Vertex{{1, -1, 1}, {0, -1, 0}}, Vertex{{1, -1, -1}, {0, -1, 0}}};

  // индексы двух треугольников на каждую из шести граней
  std::array<uint32_t, 36> m_indices = {
      0,  1,  2,  0,  2,  3,  4,  5,  6,  4,  6,  7,  8,  9,  10, 8,  10, 11,
      12, 13, 14, 12, 14, 15, 16, 17, 18, 16, 18, 19, 20, 21, 22, 20, 22, 23};

  // буферы вершин и индексов в видеопамяти
  D3D12Buffer m_vertexBuffer;
  D3D12Buffer m_indexBuffer;
};
