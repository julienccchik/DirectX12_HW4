
#include "Camera.h"

// установка позиции камеры в мире
void Camera::SetPosition(
    const DirectX::XMFLOAT3& position)
{
    m_position = position;
}

// установка точки, на которую смотрит камера
void Camera::SetTarget(
    const DirectX::XMFLOAT3& target)
{
    m_target = target;
}

// построение матрицы перспективной проекции
void Camera::SetPerspective(
    float fieldOfView,
    float aspectRatio,
    float nearPlane,
    float farPlane)
{
    m_projectionMatrix =
        DirectX::XMMatrixPerspectiveFovLH(
            fieldOfView,
            aspectRatio,
            nearPlane,
            farPlane
        );
}

// вычисление матрицы вида по позиции и цели камеры
DirectX::XMMATRIX Camera::GetViewMatrix() const
{
    return DirectX::XMMatrixLookAtLH(
        DirectX::XMLoadFloat3(&m_position),
        DirectX::XMLoadFloat3(&m_target),
        DirectX::XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f)
    );
}

// возврат матрицы проекции
DirectX::XMMATRIX Camera::GetProjectionMatrix() const
{
    return m_projectionMatrix;
}
