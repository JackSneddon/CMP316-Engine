#include "RendererBackend_DX12.h"
#include "Defenestrate/Platform/PlatformWindows.h"

#include <d3d12.h>
#include <dxgi1_6.h>
#include <d3dcompiler.h>

namespace Defenestrate
{


	struct RendererBackend_DX12::Impl
	{
		std::shared_ptr<ID3D12Device> device = nullptr;
		std::shared_ptr<ID3D12CommandQueue> commandQueue = nullptr;
		std::unique_ptr<ID3D12CommandAllocator> commandAllocator = nullptr;
		std::shared_ptr<ID3D12GraphicsCommandList> commandList = nullptr;
		std::shared_ptr<IDXGIFactory4> factory = nullptr;
		std::unique_ptr<IDXGISwapChain3> swapChain = nullptr;
		std::unique_ptr<ID3D12DescriptorHeap> rtvHeap = nullptr;
		std::unique_ptr<ID3D12Fence> fence = nullptr;
		std::unique_ptr<ID3D12RootSignature> rootSig = nullptr;
		std::unique_ptr<ID3D12PipelineState> pipelineState = nullptr;
		ID3D12Resource* renderTargets[2];
		D3D12_ROOT_PARAMETER rootParameters[1];

		HANDLE fenceEvent;
		UINT fenceVal = 0;
		UINT rtvIncrementSize = 0;
		int2 monitorDim = {};
	};


	RendererBackend_DX12::RendererBackend_DX12() : impl(std::make_unique<Impl>())
	{

	}

	RendererBackend_DX12::~RendererBackend_DX12()
	{
		impl->renderTargets[0]->Release();
		impl->renderTargets[1]->Release();
		delete[] impl->renderTargets;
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
		swapChainDesc.SampleDesc.Count = 1;
		swapChainDesc.Windowed = TRUE;

		IDXGISwapChain* tmpSC = nullptr;
		hr = factory->CreateSwapChain(commandQueue, &swapChainDesc, &tmpSC);

		// upgrade swapchain
		IDXGISwapChain3* swapChain = nullptr;
		hr = tmpSC->QueryInterface(IID_PPV_ARGS(&swapChain));
		tmpSC->Release();
		tmpSC = nullptr;
		impl->swapChain.reset(swapChain);

		// create memory descriptor heap, stores RTVs and interprerates resource memory
		ID3D12DescriptorHeap* rtvHeap = nullptr;
		D3D12_DESCRIPTOR_HEAP_DESC rtvHeapDesc = {};
		rtvHeapDesc.NumDescriptors = 2;
		rtvHeapDesc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV;
		hr = device->CreateDescriptorHeap(&rtvHeapDesc, IID_PPV_ARGS(&rtvHeap));
		impl->rtvHeap.reset(rtvHeap);

		// make render targets
		UINT rtvIncrementSize = device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
		impl->rtvIncrementSize = rtvIncrementSize;
		{
			D3D12_CPU_DESCRIPTOR_HANDLE rtvHandle(rtvHeap->GetCPUDescriptorHandleForHeapStart());
			for (UINT i = 0; i < 2; i++)
			{
				hr = swapChain->GetBuffer(i, IID_PPV_ARGS(&impl->renderTargets[i]));
				device->CreateRenderTargetView(impl->renderTargets[i], nullptr, rtvHandle);
				rtvHandle.ptr += rtvIncrementSize;
			}
		}

		// fence 
		ID3D12Fence* fence = nullptr;
		hr = device->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&fence));

		impl->fenceEvent = CreateEvent(nullptr, FALSE, FALSE, nullptr);
		impl->fence.reset(fence);
		

		// root sig
		impl->rootParameters[0].ParameterType = D3D12_ROOT_PARAMETER_TYPE_32BIT_CONSTANTS;
		impl->rootParameters[0].Constants.Num32BitValues = 1;
		impl->rootParameters[0].Constants.ShaderRegister = 0;
		impl->rootParameters[0].Constants.RegisterSpace = 0;
		impl->rootParameters[0].ShaderVisibility = D3D12_SHADER_VISIBILITY_VERTEX;

		ID3D12RootSignature* rootSig = nullptr;
		D3D12_ROOT_SIGNATURE_DESC rsd = {};
		rsd.NumParameters = _countof(impl->rootParameters);
		rsd.pParameters = impl->rootParameters;
		rsd.NumStaticSamplers = 0;
		rsd.pStaticSamplers = nullptr;
		rsd.Flags = D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT;

		ID3DBlob* signatureBlob = nullptr;
		ID3DBlob* errorBlob = nullptr;
		hr = D3D12SerializeRootSignature(&rsd, D3D_ROOT_SIGNATURE_VERSION_1, &signatureBlob, &errorBlob);
		hr = device->CreateRootSignature(0, signatureBlob->GetBufferPointer(), signatureBlob->GetBufferSize(), IID_PPV_ARGS(&rootSig));
		impl->rootSig.reset(rootSig);

		if (signatureBlob) { signatureBlob->Release(); signatureBlob = nullptr; };
		if (errorBlob) { errorBlob->Release(); errorBlob = nullptr; };

		// compile shaders
		ID3DBlob* vertexShader = nullptr;
		ID3DBlob* pixelShader = nullptr;
		hr = D3DCompileFromFile(L"Shaders/vert.hlsl", nullptr, nullptr, "main", "vs_5_0", 0, 0, &vertexShader, nullptr);
		hr = D3DCompileFromFile(L"Shaders/pix.hlsl", nullptr, nullptr, "main", "ps_5_0", 0, 0, &pixelShader, nullptr);


		// pipeline state
		D3D12_GRAPHICS_PIPELINE_STATE_DESC psoDesc = {};
		psoDesc.pRootSignature = rootSig;
		psoDesc.VS.pShaderBytecode = vertexShader->GetBufferPointer();
		psoDesc.VS.BytecodeLength = vertexShader->GetBufferSize();
		psoDesc.PS.pShaderBytecode = pixelShader->GetBufferPointer();
		psoDesc.PS.BytecodeLength = pixelShader->GetBufferSize();
		psoDesc.SampleMask = UINT_MAX;

		psoDesc.BlendState = {};
		psoDesc.BlendState.AlphaToCoverageEnable = FALSE;
		psoDesc.BlendState.IndependentBlendEnable = FALSE;
		D3D12_RENDER_TARGET_BLEND_DESC defaultRTBDesc = {};
		defaultRTBDesc.BlendEnable = FALSE;
		defaultRTBDesc.LogicOpEnable = FALSE;
		defaultRTBDesc.SrcBlend = D3D12_BLEND_ONE;
		defaultRTBDesc.DestBlend = D3D12_BLEND_ZERO;
		defaultRTBDesc.BlendOp = D3D12_BLEND_OP_ADD;
		defaultRTBDesc.SrcBlendAlpha = D3D12_BLEND_ONE;
		defaultRTBDesc.DestBlendAlpha = D3D12_BLEND_ZERO;
		defaultRTBDesc.BlendOpAlpha = D3D12_BLEND_OP_ADD;
		defaultRTBDesc.LogicOp = D3D12_LOGIC_OP_NOOP;
		defaultRTBDesc.RenderTargetWriteMask = D3D12_COLOR_WRITE_ENABLE_ALL;
		for (UINT i = 0; i < D3D12_SIMULTANEOUS_RENDER_TARGET_COUNT; i++) {
			psoDesc.BlendState.RenderTarget[i] = defaultRTBDesc;
		}

		psoDesc.RasterizerState = {};
		psoDesc.RasterizerState.FillMode = D3D12_FILL_MODE_SOLID;
		psoDesc.RasterizerState.CullMode = D3D12_CULL_MODE_BACK;
		psoDesc.RasterizerState.FrontCounterClockwise = FALSE;
		psoDesc.RasterizerState.DepthBias = D3D12_DEFAULT_DEPTH_BIAS;
		psoDesc.RasterizerState.DepthBiasClamp = D3D12_DEFAULT_DEPTH_BIAS_CLAMP;
		psoDesc.RasterizerState.SlopeScaledDepthBias = D3D12_DEFAULT_SLOPE_SCALED_DEPTH_BIAS;
		psoDesc.RasterizerState.DepthClipEnable = TRUE;
		psoDesc.RasterizerState.MultisampleEnable = FALSE;
		psoDesc.RasterizerState.AntialiasedLineEnable = FALSE;
		psoDesc.RasterizerState.ForcedSampleCount = 0;
		psoDesc.RasterizerState.ConservativeRaster = D3D12_CONSERVATIVE_RASTERIZATION_MODE_OFF;

		psoDesc.DepthStencilState = {};
		psoDesc.DepthStencilState.DepthEnable = FALSE;
		psoDesc.DepthStencilState.DepthWriteMask = D3D12_DEPTH_WRITE_MASK_ALL;
		psoDesc.DepthStencilState.DepthFunc = D3D12_COMPARISON_FUNC_GREATER;
		psoDesc.DepthStencilState.StencilEnable = FALSE;
		psoDesc.DepthStencilState.StencilReadMask = D3D12_DEFAULT_STENCIL_READ_MASK;
		psoDesc.DepthStencilState.StencilWriteMask = D3D12_DEFAULT_STENCIL_WRITE_MASK;
		psoDesc.DepthStencilState.FrontFace.StencilFailOp = D3D12_STENCIL_OP_KEEP;
		psoDesc.DepthStencilState.FrontFace.StencilDepthFailOp = D3D12_STENCIL_OP_KEEP;
		psoDesc.DepthStencilState.FrontFace.StencilPassOp = D3D12_STENCIL_OP_KEEP;
		psoDesc.DepthStencilState.FrontFace.StencilFunc = D3D12_COMPARISON_FUNC_ALWAYS;
		psoDesc.DepthStencilState.BackFace.StencilFailOp = D3D12_STENCIL_OP_KEEP;
		psoDesc.DepthStencilState.BackFace.StencilDepthFailOp = D3D12_STENCIL_OP_KEEP;
		psoDesc.DepthStencilState.BackFace.StencilPassOp = D3D12_STENCIL_OP_KEEP;
		psoDesc.DepthStencilState.BackFace.StencilFunc = D3D12_COMPARISON_FUNC_ALWAYS;

		psoDesc.InputLayout.pInputElementDescs = nullptr;
		psoDesc.InputLayout.NumElements = 0;
		psoDesc.IBStripCutValue = D3D12_INDEX_BUFFER_STRIP_CUT_VALUE_DISABLED;
		psoDesc.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
		psoDesc.NumRenderTargets = 1;
		psoDesc.RTVFormats[0] = DXGI_FORMAT_R8G8B8A8_UNORM;
		psoDesc.SampleDesc.Count = 1;
		psoDesc.SampleDesc.Quality = 0;

		ID3D12PipelineState* pipelineState = nullptr;
		hr = device->CreateGraphicsPipelineState(&psoDesc, IID_PPV_ARGS(&pipelineState));
		impl->pipelineState.reset(pipelineState);

		vertexShader->Release();
		vertexShader = nullptr;
		pixelShader->Release();
		pixelShader = nullptr;

	}

	void RendererBackend_DX12::Clear(const float4& colour)
	{
		HRESULT hr;
		hr = impl->commandAllocator->Reset();
		hr = impl->commandList->Reset(impl->commandAllocator.get(), nullptr);

		UINT backBufferIdx = impl->swapChain->GetCurrentBackBufferIndex();

		{
			D3D12_RESOURCE_BARRIER barrier = {};
			barrier.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
			barrier.Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;
			barrier.Transition.pResource = impl->renderTargets[backBufferIdx];
			barrier.Transition.StateBefore = D3D12_RESOURCE_STATE_PRESENT;
			barrier.Transition.StateAfter = D3D12_RESOURCE_STATE_RENDER_TARGET;
			barrier.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
			impl->commandList->ResourceBarrier(1, &barrier);
		}

		D3D12_CPU_DESCRIPTOR_HANDLE rtvHandle = impl->rtvHeap->GetCPUDescriptorHandleForHeapStart();
		rtvHandle.ptr += backBufferIdx * impl->rtvIncrementSize;

		// clear render target
		float c[4] = {colour.r, colour.g, colour.b, colour.a};
		impl->commandList->ClearRenderTargetView(rtvHandle, c, 0, nullptr);

		// set viewport and scissor
		D3D12_VIEWPORT viewport = { 0.0f, 0.0f, static_cast<float>(impl->monitorDim.x) , static_cast<float>(impl->monitorDim.y) };
		D3D12_RECT scissorRect = { 0,0,impl->monitorDim.x, impl->monitorDim.y };
		impl->commandList->RSSetViewports(1, &viewport);
		impl->commandList->RSSetScissorRects(1, &scissorRect);

		impl->commandList->OMSetRenderTargets(1, &rtvHandle, FALSE, nullptr);
		impl->commandList->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		impl->commandList->SetGraphicsRootSignature(impl->rootSig.get());
		impl->commandList->SetPipelineState(impl->pipelineState.get());

		// draw tri
		static UINT triAngle = 0;
		triAngle++;
		impl->commandList->SetGraphicsRoot32BitConstant(0, triAngle, 0);
		impl->commandList->DrawInstanced(3, 1, 0, 0);

		{
			D3D12_RESOURCE_BARRIER barrier = {};
			barrier.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
			barrier.Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;
			barrier.Transition.pResource = impl->renderTargets[backBufferIdx];
			barrier.Transition.StateBefore = D3D12_RESOURCE_STATE_RENDER_TARGET;
			barrier.Transition.StateAfter = D3D12_RESOURCE_STATE_PRESENT;
			barrier.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
			impl->commandList->ResourceBarrier(1, &barrier);
		}

		hr = impl->commandList->Close();

		ID3D12CommandList* commandLists[] = { impl->commandList.get()};
		impl->commandQueue->ExecuteCommandLists(1, commandLists);

		hr = impl->swapChain->Present(1, 0);

		// Wait on the CPU for the GPU frame to finish
		const UINT64 currentFenceValue = ++impl->fenceVal;
		hr = impl->commandQueue->Signal(impl->fence.get(), currentFenceValue);

		if (impl->fence->GetCompletedValue() < currentFenceValue) {
			hr = impl->fence->SetEventOnCompletion(currentFenceValue, impl->fenceEvent);
			WaitForSingleObject(impl->fenceEvent, INFINITE);
		}
	}

	void RendererBackend_DX12::DrawIndexed()
	{
	}

	std::shared_ptr<ID3D12Device> RendererBackend_DX12::GetDevice()
	{
		return impl->device;
	}
	std::shared_ptr<ID3D12CommandQueue> RendererBackend_DX12::GetCommandQueue()
	{
		return impl->commandQueue;
	}
	std::shared_ptr<ID3D12GraphicsCommandList> RendererBackend_DX12::GetCommandList()
	{
		return impl->commandList;
	}
	std::shared_ptr<IDXGIFactory4> RendererBackend_DX12::GetFactory()
	{
		return impl->factory;
	}
}