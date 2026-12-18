
// данные, приходящие из вершинного шейдера
struct PixelInput
{
    float4 position : SV_POSITION;
    float3 worldPosition : TEXCOORD0;
    float3 normal : NORMAL;
};

// матрицы сцены из константного буфера b0
cbuffer SceneConstants : register(b0)
{
    float4x4 worldMatrix;
    float4x4 viewMatrix;
    float4x4 projectionMatrix;
};

// параметры освещения из константного буфера b1
cbuffer LightingConstants : register(b1)
{
    float4 lightPosition;
    float4 lightColor;
    float4 cameraPosition;

    float4 ambientColor;
    float4 materialColor;

    float shininess;
    float3 padding;
};

// расчёт цвета пикселя по модели фонга
float4 main(PixelInput input) : SV_TARGET
{
    // нормализуем нормаль к поверхности

    float3 normal = normalize(input.normal);

    // направление от пикселя к источнику света

    float3 lightDirection = normalize(
        lightPosition.xyz - input.worldPosition
    );

    // направление от пикселя к камере

    float3 viewDirection = normalize(
        cameraPosition.xyz - input.worldPosition
    );

    // направление отражённого луча

    float3 reflectionDirection = reflect(
        -lightDirection,
        normal
    );

    // фоновое освещение

    float3 ambient =
        ambientColor.rgb * materialColor.rgb;

    // диффузное освещение по углу между нормалью и светом

    float diffuseIntensity = max(
        dot(normal, lightDirection),
        0.0f
    );

    float3 diffuse =
        diffuseIntensity *
        lightColor.rgb *
        materialColor.rgb;

    // зеркальное освещение по углу между взглядом и отражением

    float specularIntensity = pow(
        max(dot(viewDirection, reflectionDirection), 0.0f),
        shininess
    );

    float3 specular =
        specularIntensity * lightColor.rgb;

    // складываем все составляющие освещения

    float3 finalColor =
        ambient + diffuse + specular;

    return float4(finalColor, 1.0f);
}
