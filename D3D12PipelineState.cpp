
#include "D3D12PipelineState.h"

// создание объекта состояния конвейера графики
bool D3D12PipelineState::Initialize(ID3D12Device* device,
                                    ID3D12RootSignature* rootSignature,
                                    const D3D12_SHADER_BYTECODE& vertexShader,
                                    const D3D12_SHADER_BYTECODE& pixelShader) {
  if (device == nullptr || rootSignature == nullptr ||
      vertexShader.pShaderBytecode == nullptr ||
      pixelShader.pShaderBytecode == nullptr) {
    return false;
  }

  // описываем разметку входных вершин: позиция и нормаль
  // D3D12_INPUT_ELEMENT_DESC — структура, описывающая один элемент входных
  // данных вершины
  D3D12_INPUT_ELEMENT_DESC inputLayout[] = {
      {"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0,
       D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0},
      {"NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12,
       D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0}};

  D3D12_GRAPHICS_PIPELINE_STATE_DESC desc = {};

  // привязываем rootSignature
  desc.pRootSignature = rootSignature;

  // назначаем вершинный и пиксельный шейдеры
  desc.VS = vertexShader;
  desc.PS = pixelShader;

  // подключаем разметку входных вершин
  desc.InputLayout.pInputElementDescs = inputLayout;
  desc.InputLayout.NumElements = 2;

  // настраиваем растеризатор: сплошная заливка и отключённая отсечка граней
  desc.RasterizerState.FillMode = D3D12_FILL_MODE_SOLID;
  desc.RasterizerState.CullMode = D3D12_CULL_MODE_NONE;
  desc.RasterizerState.FrontCounterClockwise = FALSE;
  desc.RasterizerState.DepthBias = D3D12_DEFAULT_DEPTH_BIAS;
  desc.RasterizerState.DepthBiasClamp = D3D12_DEFAULT_DEPTH_BIAS_CLAMP;
  desc.RasterizerState.SlopeScaledDepthBias =
      D3D12_DEFAULT_SLOPE_SCALED_DEPTH_BIAS;
  desc.RasterizerState.DepthClipEnable = TRUE;
  desc.RasterizerState.MultisampleEnable = FALSE;
  desc.RasterizerState.AntialiasedLineEnable = FALSE;
  desc.RasterizerState.ForcedSampleCount = 0;
  desc.RasterizerState.ConservativeRaster =
      D3D12_CONSERVATIVE_RASTERIZATION_MODE_OFF;

  // отключаем смешивание цветов
  desc.BlendState.AlphaToCoverageEnable = FALSE;
  desc.BlendState.IndependentBlendEnable = FALSE;

  const D3D12_RENDER_TARGET_BLEND_DESC defaultBlend = {
      FALSE,
      FALSE,
      D3D12_BLEND_ONE,
      D3D12_BLEND_ZERO,
      D3D12_BLEND_OP_ADD,
      D3D12_BLEND_ONE,
      D3D12_BLEND_ZERO,
      D3D12_BLEND_OP_ADD,
      D3D12_LOGIC_OP_NOOP,
      D3D12_COLOR_WRITE_ENABLE_ALL};

  for (UINT i = 0; i < 8; ++i) {
    desc.BlendState.RenderTarget[i] = defaultBlend;
  }

  // маска выборки для всех пикселей
  desc.SampleMask = UINT_MAX;

  // примитивы рисуются как треугольники
  desc.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;

  // одна цель рендера в формате r8g8b8a8
  desc.NumRenderTargets = 1;
  desc.RTVFormats[0] = DXGI_FORMAT_R8G8B8A8_UNORM;

  // формат буфера глубины
  desc.DSVFormat = DXGI_FORMAT_D32_FLOAT;

  // включает проверку и запись глубины
  desc.DepthStencilState.DepthEnable = TRUE;
  desc.DepthStencilState.DepthWriteMask = D3D12_DEPTH_WRITE_MASK_ALL;

  desc.DepthStencilState.DepthFunc = D3D12_COMPARISON_FUNC_LESS;

  desc.DepthStencilState.StencilEnable = FALSE;

  // отключаем мультисэмплинг
  desc.SampleDesc.Count = 1;
  desc.SampleDesc.Quality = 0;

  // создаём состояние конвейера из описания
  HRESULT hr = device->CreateGraphicsPipelineState(
      &desc, IID_PPV_ARGS(m_pipelineState.GetAddressOf()));

  return SUCCEEDED(hr);
}

// возврат указателя на состояние конвейера
ID3D12PipelineState* D3D12PipelineState::GetPipelineState() const {
  return m_pipelineState.Get();
}
