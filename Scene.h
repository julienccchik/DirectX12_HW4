
#pragma once

#include <DirectXMath.h>
#include <d3d12.h>

#include "Camera.h"
#include "D3D12ConstantBuffer.h"
#include "RenderConstants.h"

// класс сцены: хранит камеру, константные буферы с матрицами и освещением
// и параметры света и материала, которые передаются в шейдеры Constant Buffer
class Scene {
 public:
  Scene() = default;

  bool Initialize(ID3D12Device* device, float width, float height);

  // обновление сцены с учётом времени, прошедшего с прошлого кадра
  void Update(float deltaTime);

  // адреса константных буферов сцены и освещения для GPU
  D3D12_GPU_VIRTUAL_ADDRESS GetSceneCBAddress() const;
  D3D12_GPU_VIRTUAL_ADDRESS GetLightingCBAddress() const;

 private:
  Camera m_camera;

  D3D12ConstantBuffer m_sceneConstantBuffer;
  D3D12ConstantBuffer m_lightingConstantBuffer;

  SceneConstants m_sceneConstants = {};
  LightingConstants m_lightingConstants = {};

  // текущий угол поворота куба вокруг оси y
  float m_rotationAngle = 0.0f;
};
