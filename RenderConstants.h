
#pragma once

#include <DirectXMath.h>

#include <cstddef>
// описывает структуры с данными, которые приложение передаёт в шейдеры DirectX
// 12
// alignas(16) — выравнивает структуру по границе 16 байт, это важно для
// корректной работы с данными шейдеров структура параметров сцены
struct alignas(16) SceneConstants {
  DirectX::XMFLOAT4X4 worldMatrix;
  DirectX::XMFLOAT4X4 viewMatrix;
  DirectX::XMFLOAT4X4 projectionMatrix;
};

// параметры освещения
struct alignas(16) LightingConstants {
  DirectX::XMFLOAT4 lightPosition;
  DirectX::XMFLOAT4 lightColor;
  DirectX::XMFLOAT4 cameraPosition;

  DirectX::XMFLOAT4 ambientColor;
  DirectX::XMFLOAT4 materialColor;

  float shininess;
  // padding — это три дополнительных числа, которые нужны для выравнивания
  // данных
  float padding[3];
};

// static_assert — проверка, которая выполняется ещё во время компиляции
// размеры структур и их расположения должны соответствовать ожиданиям шейдеров
static_assert(sizeof(SceneConstants) == 192,
              "SceneConstants size must be 192 bytes");

static_assert(sizeof(LightingConstants) == 96,
              "LightingConstants size must be 96 bytes");
