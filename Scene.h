
#pragma once

#include <DirectXMath.h>
#include <d3d12.h>

#include "Camera.h"
#include "D3D12ConstantBuffer.h"
#include "RenderConstants.h"

// класс, который управляет параметрами сцены: камерой, матрицами преобразования
// и освещением, а также передаёт эти данные в шейдеры через Constant Buffer
class Scene {
 public:
  Scene() = default;

  bool Initialize(ID3D12Device* device, float width, float height);

  void Update();

  // эти методы возвращают GPU-адреса двух Constant Buffer
  D3D12_GPU_VIRTUAL_ADDRESS GetSceneCBAddress() const;
  D3D12_GPU_VIRTUAL_ADDRESS GetLightingCBAddress() const;

 private:
  Camera m_camera;

  D3D12ConstantBuffer m_sceneConstantBuffer;
  D3D12ConstantBuffer m_lightingConstantBuffer;

  SceneConstants m_sceneConstants = {};
  LightingConstants m_lightingConstants = {};
};
