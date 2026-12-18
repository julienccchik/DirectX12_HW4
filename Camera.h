
#pragma once

#include <DirectXMath.h>

class Camera {
 public:
  Camera() = default;

  void SetPosition(
      // XMFLOAT3 — структура с тремя числами типа float
      const DirectX::XMFLOAT3& position);

  // точка, на которую смотрит камера
  void SetTarget(const DirectX::XMFLOAT3& target);

  // угол обзора, соотношение ширины и высоты, ближняя и дальние плоскости
  // отсечения
  void SetPerspective(float fieldOfView, float aspectRatio, float nearPlane,
                      float farPlane);

  DirectX::XMMATRIX GetViewMatrix() const;
  DirectX::XMMATRIX GetProjectionMatrix() const;

 private:
  // вектор из трёх чисел
  DirectX::XMFLOAT3 m_position = {0.0f, 0.0f, -5.0f};

  DirectX::XMFLOAT3 m_target = {0.0f, 0.0f, 0.0f};
  // матрица 4 на 4
  DirectX::XMMATRIX m_projectionMatrix = DirectX::XMMatrixIdentity();
};
