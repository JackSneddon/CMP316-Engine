#include "RendererBackend_DX12.h"
#include "Defenestrate/Platform/PlatformWindows.h"

#include <d3d12.h>
#include <dxgi1_6.h>
#include <d3dcompiler.h>

namespace Defenestrate
{
	struct RendererBackend_DX12::Impl
	{
		std::unique_ptr<ID3D12Device> device = nullptr;
		std::unique_ptr<ID3D12CommandQueue> commandQueue = nullptr;
		std::unique_ptr<ID3D12CommandAllocator> commandAllocator = nullptr;
		std::unique_ptr<ID3D12GraphicsCommandList> commandList = nullptr;
		std::unique_ptr<IDXGIFactory4> factory = nullptr;

		int2 monitorDim = {};
	};

	RendererBackend_DX12::RendererBackend_DX12() : impl(std::make_unique<Impl>())
	{

	}

	RendererBackend_DX12::~RendererBackend_DX12()
	{
	}
	void RendererBackend_DX12::Init(WindowHandle windHandle, std::shared_ptr<Platform> platformPtr)
	{
		platform = platformPtr;
		HRESULT hr;

		// create device, virtual GPU representation
		ID3D12Device* device = nullptr;
		hr = D3D12CreateDevice(nullptr, D3D_FEATURE_LEVEL_11_0, IID_PPV_ARGS(&device));
		impl->device.reset(device);

		// create command queue, used to decide order commands should execute
		ID3D12CommandQueue* commandQueue = nullptr;
		D3D12_COMMAND_QUEUE_DESC queueDesc = {};
		queueDesc.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
		queueDesc.Flags = D3D12_COMMAND_QUEUE_FLAG_NONE;
		hr = device->CreateCommandQueue(&queueDesc, IID_PPV_ARGS(&commandQueue));
		impl->commandQueue.reset(commandQueue);

		// create command allocator, used to allocate memory on GPU for commands
		ID3D12CommandAllocator* commandAllocator = nullptr;
		hr = device->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&commandAllocator));
		hr = commandAllocator->Reset();
		impl->commandAllocator.reset(commandAllocator);

		// create command list, stores a list of commands to run on GPU
		ID3D12GraphicsCommandList* commandList = nullptr;
		hr = device->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_DIRECT, commandAllocator, nullptr, IID_PPV_ARGS(&commandList));
		hr = commandList->Close();
		impl->commandList.reset(commandList);

		// helps create swap chain
		IDXGIFactory4* factory = nullptr;
		hr = CreateDXGIFactory1(IID_PPV_ARGS(&factory));
		impl->factory.reset(factory);

		// get monitor resolution
		IDXGIAdapter* adapter = nullptr;
		IDXGIOutput* adapterOutput = nullptr;
		DXGI_OUTPUT_DESC d = {};
		hr = factory->EnumAdapters(0, &adapter);
		hr = adapter->EnumOutputs(0, &adapterOutput);
		adapterOutput->GetDesc(&d);
		impl->monitorDim = { d.DesktopCoordinates.right - d.DesktopCoordinates.left, d.DesktopCoordinates.bottom - d.DesktopCoordinates.top };

		// create swap chain
		DXGI_SWAP_CHAIN_DESC swapChainDesc = {};
		swapChainDesc.BufferCount = 2;
		swapChainDesc.BufferDesc.Width = impl->monitorDim.x;
		swapChainDesc.BufferDesc.Height = impl->monitorDim.y;
		swapChainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
		swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
		swapChainDesc.OutputWindow = (HWND)platform->GetWindowRawHandle(windHandle);

	}

	void RendererBackend_DX12::Clear(const float4& colour)
	{
	}

	void RendererBackend_DX12::DrawIndexed()
	{
	}
}