
#include "Scene.h"

// настройка камеры, света и константных буферов сцены
bool Scene::Initialize(ID3D12Device* device, float width, float height) {
  if (device == nullptr || width <= 0.0f || height <= 0.0f) {
    return false;
  }

  // ставим камеру в точку и направляем её
  m_camera.SetPosition(DirectX::XMFLOAT3(4.0f, 3.0f, -6.0f));

  m_camera.SetTarget(DirectX::XMFLOAT3(0.0f, 0.0f, 0.0f));

  // задаём перспективу с углом обзора 45 градусов
  m_camera.SetPerspective(DirectX::XMConvertToRadians(45.0f), width / height,
                          0.1f, 100.0f);

  // создаём константный буфер с матрицами сцены
  if (!m_sceneConstantBuffer.Initialize(device, sizeof(SceneConstants))) {
    return false;
  }

  // создаём константный буфер с параметрами освещения
  if (!m_lightingConstantBuffer.Initialize(device, sizeof(LightingConstants))) {
    return false;
  }

  // задаём начальные параметры света, камеры и материала
  m_lightingConstants.lightPosition =
      DirectX::XMFLOAT4(-3.0f, 4.0f, -3.0f, 1.0f);

  m_lightingConstants.lightColor = DirectX::XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);

  m_lightingConstants.cameraPosition = DirectX::XMFLOAT4(4, 3, -6, 1);

  m_lightingConstants.ambientColor =
      DirectX::XMFLOAT4(0.15f, 0.15f, 0.15f, 1.0f);

  m_lightingConstants.materialColor = DirectX::XMFLOAT4(0.2f, 0.5f, 1.0f, 1.0f);

  m_lightingConstants.shininess = 32.0f;

  // считаем начальные матрицы и отправляем константы на gpu
  Update(0.0f);

  return true;
}

// обновление матриц и загрузка констант сцены и света на gpu
void Scene::Update(float deltaTime) {
  using namespace DirectX;

  // накапливаем угол поворота куба вокруг оси y
  const float rotationSpeed = 1.0f;

  m_rotationAngle += deltaTime * rotationSpeed;

  // мировая матрица: куб постоянно вращается вокруг оси y
  XMMATRIX worldMatrix = XMMatrixRotationY(m_rotationAngle);

  // берём матрицы вида и проекции у камеры
  XMMATRIX viewMatrix = m_camera.GetViewMatrix();
  XMMATRIX projectionMatrix = m_camera.GetProjectionMatrix();

  // транспонируем матрицы для передачи в hlsl
  XMStoreFloat4x4(&m_sceneConstants.worldMatrix,
                  XMMatrixTranspose(worldMatrix));

  XMStoreFloat4x4(&m_sceneConstants.viewMatrix, XMMatrixTranspose(viewMatrix));

  XMStoreFloat4x4(&m_sceneConstants.projectionMatrix,
                  XMMatrixTranspose(projectionMatrix));

  // копируем данные в буферы, доступные видеокарте
  m_sceneConstantBuffer.Update(&m_sceneConstants, sizeof(SceneConstants));

  m_lightingConstantBuffer.Update(&m_lightingConstants,
                                  sizeof(LightingConstants));
}

// адрес константного буфера сцены в видеопамяти
D3D12_GPU_VIRTUAL_ADDRESS Scene::GetSceneCBAddress() const {
  return m_sceneConstantBuffer.GetGPUVirtualAddress();
}

// адрес константного буфера освещения в видеопамяти
D3D12_GPU_VIRTUAL_ADDRESS Scene::GetLightingCBAddress() const {
  return m_lightingConstantBuffer.GetGPUVirtualAddress();
}
