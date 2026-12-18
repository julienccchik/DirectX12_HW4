
#include "D3D12SwapChain.h"

#pragma comment(lib, "dxgi.lib")

// создание цепочки обмена и представлений для задних буферов
bool D3D12SwapChain::Initialize(ID3D12Device* device,
                                ID3D12CommandQueue* commandQueue,
                                HWND windowHandle, UINT width, UINT height) {
  // проверяем входные параметры
  if (device == nullptr || commandQueue == nullptr || windowHandle == nullptr ||
      width == 0 || height == 0) {
    return false;
  }

  // HRESULT — специальный тип данных Windows, который используется для передачи
  // информации о результате выполнения функций
  HRESULT hr = S_OK;

  // создаём фабрику dxgi для работы с цепочкой обмена
  // фабрика DXGI — это специальный объект DirectX, который помогает создавать и
  // находить графические устройства и объекты, необходимые для вывода
  // изображения на экран
  Microsoft::WRL::ComPtr<IDXGIFactory4> factory;

  hr = CreateDXGIFactory2(0, IID_PPV_ARGS(factory.GetAddressOf()));

  if (FAILED(hr)) {
    return false;
  }

  // описываем параметры цепочки обмена
  DXGI_SWAP_CHAIN_DESC1 swapChainDesc = {};

  swapChainDesc.Width = width;
  swapChainDesc.Height = height;

  swapChainDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;

  swapChainDesc.Stereo = FALSE;

  swapChainDesc.SampleDesc.Count = 1;
  swapChainDesc.SampleDesc.Quality = 0;

  swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;

  swapChainDesc.BufferCount = m_bufferCount;

  swapChainDesc.Scaling = DXGI_SCALING_STRETCH;

  swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;

  swapChainDesc.AlphaMode = DXGI_ALPHA_MODE_UNSPECIFIED;

  swapChainDesc.Flags = 0;

  // создаём саму цепочку обмена для окна
  Microsoft::WRL::ComPtr<IDXGISwapChain1> swapChain;

  hr = factory->CreateSwapChainForHwnd(commandQueue, windowHandle,
                                       &swapChainDesc, nullptr, nullptr,
                                       swapChain.GetAddressOf());

  if (FAILED(hr)) {
    return false;
  }

  // получаем интерфейс для смены заднего буфера
  // в DirectX интерфейс — это набор доступных методов, через которые мы можем
  // обращаться к объекту
  hr = swapChain->QueryInterface(IID_PPV_ARGS(m_swapChain.GetAddressOf()));

  if (FAILED(hr)) {
    return false;
  }

  // создаём кучу дескрипторов для целей рендера
  D3D12_DESCRIPTOR_HEAP_DESC rtvHeapDesc = {};

  rtvHeapDesc.NumDescriptors = m_bufferCount;
  rtvHeapDesc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV;
  rtvHeapDesc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_NONE;
  rtvHeapDesc.NodeMask = 0;

  hr = device->CreateDescriptorHeap(&rtvHeapDesc,
                                    IID_PPV_ARGS(m_rtvHeap.GetAddressOf()));

  if (FAILED(hr)) {
    return false;
  }

  // узнаём размер одного дескриптора в куче
  m_rtvDescriptorSize =
      device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);

  // получаем задние буферы и создаём для каждого представление цели рендера
  D3D12_CPU_DESCRIPTOR_HANDLE rtvHandle =
      m_rtvHeap->GetCPUDescriptorHandleForHeapStart();

  for (UINT i = 0; i < m_bufferCount; ++i) {
    hr = m_swapChain->GetBuffer(i,
                                IID_PPV_ARGS(m_backBuffers[i].GetAddressOf()));

    if (FAILED(hr)) {
      return false;
    }

    device->CreateRenderTargetView(m_backBuffers[i].Get(), nullptr, rtvHandle);

    rtvHandle.ptr += m_rtvDescriptorSize;
  }

  // отключаем переключение в полноэкранный режим по alt+enter, чтобы не
  // возникли ошибки
  hr = factory->MakeWindowAssociation(windowHandle, DXGI_MWA_NO_ALT_ENTER);

  if (FAILED(hr)) {
    return false;
  }

  return true;
}

// показ готового кадра с вертикальной синхронизацией
void D3D12SwapChain::Present() {
  if (m_swapChain) {
    m_swapChain->Present(1, 0);
  }
}

// индекс текущего заднего буфера
UINT D3D12SwapChain::GetCurrentBackBufferIndex() const {
  if (m_swapChain) {
    return m_swapChain->GetCurrentBackBufferIndex();
  }

  return 0;
}

// возврат указателя на цепочку обмена
IDXGISwapChain3* D3D12SwapChain::GetSwapChain() const {
  return m_swapChain.Get();
}

// получение текущего заднего буфера
ID3D12Resource* D3D12SwapChain::GetCurrentBackBuffer() const {
  if (!m_swapChain) {
    return nullptr;
  }

  const UINT index = GetCurrentBackBufferIndex();

  return m_backBuffers[index].Get();
}

// дескриптор цели рендера для текущего заднего буфера
D3D12_CPU_DESCRIPTOR_HANDLE
D3D12SwapChain::GetCurrentRTV() const {
  D3D12_CPU_DESCRIPTOR_HANDLE handle = {};

  if (!m_rtvHeap || !m_swapChain) {
    return handle;
  }

  handle = m_rtvHeap->GetCPUDescriptorHandleForHeapStart();

  const UINT index = GetCurrentBackBufferIndex();

  handle.ptr += static_cast<SIZE_T>(index) * m_rtvDescriptorSize;

  return handle;
}
