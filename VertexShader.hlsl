
// данные вершины на входе вершинного шейдера
struct VertexInput
{
    float3 position : POSITION;
    float3 normal : NORMAL;
};

// данные, передаваемые из вершинного шейдера в пиксельный
struct PixelInput
{
    float4 position : SV_POSITION;
    float3 worldPosition : TEXCOORD0;
    float3 normal : NORMAL;
};

// матрицы сцены из константного буфера b0
// register(b0) — указывает, что этот буфер привязан к регистру b0
cbuffer SceneConstants : register(b0)
{
    float4x4 worldMatrix;
    float4x4 viewMatrix;
    float4x4 projectionMatrix;
};

// преобразование вершины и нормали
PixelInput main(VertexInput input)
{
    PixelInput output;

    // переводим позицию вершины в мировые координаты

    float4 worldPosition =
        mul(float4(input.position, 1.0f), worldMatrix);

    output.worldPosition = worldPosition.xyz;

    // переводим позицию в однородные координаты 

    float4 viewPosition =
        mul(worldPosition, viewMatrix);

    output.position =
        mul(viewPosition, projectionMatrix);

    // переводим нормаль в мировые координаты и нормализуем

    output.normal = normalize(
        mul(input.normal, (float3x3) worldMatrix)
    );

    return output;
}
