#include "RendererBackend_DX12.h"
#include "Defenestrate/Platform/PlatformWindows.h"
#include "Defenestrate/Subsystems/Implementations/Renderer/GraphicsContext_DX12.h"
#include "FrameBuffer_DX12.h"
#include "SwapChain_DX12.h"

#include <d3d12.h>
#include <dxgi1_6.h>
#include <d3dcompiler.h>

namespace Defenestrate
{


	struct RendererBackend_DX12::Impl
	{
		std::unique_ptr<ID3D12Fence> fence = nullptr;
		std::unique_ptr<ID3D12RootSignature> rootSig = nullptr;
		std::unique_ptr<ID3D12PipelineState> pipelineState = nullptr;
		D3D12_ROOT_PARAMETER rootParameters[2];

		HANDLE fenceEvent;
		UINT fenceVal = 0;
		int2 monitorDim = {};
		RECT monitorRect = {};


		std::vector<std::shared_ptr<SwapChain_DX12>> swapChains;
		std::shared_ptr<FrameBuffer_DX12> renderTarget;
	};


	RendererBackend_DX12::RendererBackend_DX12() : impl(std::make_unique<Impl>())
	{

	}

	RendererBackend_DX12::~RendererBackend_DX12()
	{
		impl->fence->Release();
		impl->rootSig->Release();
		impl->pipelineState->Release();
	}

	void RendererBackend_DX12::Init(std::shared_ptr<Platform> platformPtr)
	{
		platform = platformPtr;
		HRESULT hr;
		context = GraphicsContext::CreateContext();
		auto _context = std::reinterpret_pointer_cast<GraphicsContext_DX12>(context);

		//ID3D12Debug* debug = nullptr;
		//if (SUCCEEDED(D3D12GetDebugInterface(IID_PPV_ARGS(&debug))))
		//	debug->EnableDebugLayer();

		// create device, virtual GPU representation
		ID3D12Device* device = nullptr;
		hr = D3D12CreateDevice(nullptr, D3D_FEATURE_LEVEL_11_0, IID_PPV_ARGS(&device));
		_context->device.reset(device);

		// create command queue, used to decide order commands should execute
		ID3D12CommandQueue* commandQueue = nullptr;
		D3D12_COMMAND_QUEUE_DESC queueDesc = {};
		queueDesc.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
		queueDesc.Flags = D3D12_COMMAND_QUEUE_FLAG_NONE;
		hr = device->CreateCommandQueue(&queueDesc, IID_PPV_ARGS(&commandQueue));
		_context->commandQueue.reset(commandQueue);

		// create command allocator, used to allocate memory on GPU for commands
		ID3D12CommandAllocator* commandAllocator = nullptr;
		hr = device->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&commandAllocator));
		hr = commandAllocator->Reset();
		_context->commandAllocator.reset(commandAllocator);

		// create command list, stores a list of commands to run on GPU
		ID3D12GraphicsCommandList* commandList = nullptr;
		hr = device->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_DIRECT, commandAllocator, nullptr, IID_PPV_ARGS(&commandList));
		hr = commandList->Close();
		_context->commandList.reset(commandList);

		// helps create swap chain
		IDXGIFactory4* factory = nullptr;
		hr = CreateDXGIFactory1(IID_PPV_ARGS(&factory));
		_context->factory.reset(factory);

		// get monitor resolution
		IDXGIAdapter* adapter = nullptr;
		IDXGIOutput* adapterOutput = nullptr;
		DXGI_OUTPUT_DESC d = {};
		hr = factory->EnumAdapters(0, &adapter);
		hr = adapter->EnumOutputs(0, &adapterOutput);
		adapterOutput->GetDesc(&d);
		impl->monitorRect = d.DesktopCoordinates;
		impl->monitorDim = { d.DesktopCoordinates.right - d.DesktopCoordinates.left, d.DesktopCoordinates.bottom - d.DesktopCoordinates.top };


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

		impl->rootParameters[1].ParameterType = D3D12_ROOT_PARAMETER_TYPE_SRV;
		impl->rootParameters[1].Descriptor.RegisterSpace = 0;
		impl->rootParameters[1].Descriptor.ShaderRegister = 0;
		impl->rootParameters[1].ShaderVisibility = D3D12_SHADER_VISIBILITY_ALL;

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
		hr = D3DCompileFromFile(L"Shaders/vert.hlsl", nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE, "main", "vs_5_1", 0, 0, &vertexShader, &errorBlob);
		DFS_ASSERT_MSG(SUCCEEDED(hr), (const char*)errorBlob->GetBufferPointer());
		hr = D3DCompileFromFile(L"Shaders/pix.hlsl", nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE, "main", "ps_5_1", 0, 0, &pixelShader, &errorBlob);
		DFS_ASSERT_MSG(SUCCEEDED(hr), (const char*)errorBlob->GetBufferPointer());

		if (signatureBlob) { signatureBlob->Release(); signatureBlob = nullptr; };
		if (errorBlob) { errorBlob->Release(); errorBlob = nullptr; };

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
		psoDesc.RasterizerState.FrontCounterClockwise = TRUE;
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

		/*D3D12_INPUT_ELEMENT_DESC elems[] = {
			{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 }
		};
		psoDesc.InputLayout = { elems, _countof(elems) };*/
		psoDesc.InputLayout.NumElements = 0;
		psoDesc.InputLayout.pInputElementDescs = nullptr;
		psoDesc.IBStripCutValue = D3D12_INDEX_BUFFER_STRIP_CUT_VALUE_DISABLED;
		psoDesc.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
		psoDesc.NumRenderTargets = 1;
		psoDesc.RTVFormats[0] = DXGI_FORMAT_R8G8B8A8_UNORM;
		psoDesc.SampleDesc.Count = 1;
		psoDesc.SampleDesc.Quality = 0;

		ID3D12PipelineState* pipelineState = nullptr;
		hr = device->CreateGraphicsPipelineState(&psoDesc, IID_PPV_ARGS(&pipelineState));
		DFS_ASSERT(SUCCEEDED(hr));
		impl->pipelineState.reset(pipelineState);

		vertexShader->Release();
		vertexShader = nullptr;
		pixelShader->Release();
		pixelShader = nullptr;

	}

	void RendererBackend_DX12::BeginFrame()
	{
		HRESULT hr;
		auto _context = std::reinterpret_pointer_cast<GraphicsContext_DX12>(context);

		auto size = impl->swapChains.size();
		impl->swapChains.clear();
		impl->swapChains.reserve(size);
		impl->renderTarget = nullptr;

		hr = _context->commandAllocator->Reset(); DFS_ASSERT(SUCCEEDED(hr));
		hr = _context->commandList->Reset(_context->commandAllocator.get(), nullptr); DFS_ASSERT(SUCCEEDED(hr));

		_context->commandList->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		_context->commandList->SetGraphicsRootSignature(impl->rootSig.get());
		_context->commandList->SetPipelineState(impl->pipelineState.get());
		_context->commandList->SetGraphicsRoot32BitConstant(0, 0, 0);

	}

	void RendererBackend_DX12::Clear(const float4& colour)
	{
		HRESULT hr;
		auto _context = std::reinterpret_pointer_cast<GraphicsContext_DX12>(context);

		if (impl->renderTarget) impl->renderTarget->Clear(colour);
		for (auto& sc : impl->swapChains)
		{
			if (!sc) continue;
			sc->Clear(colour);
		}
	}

	void RendererBackend_DX12::SetSceneTarget(FrameBufferRef target)
	{
		HRESULT hr;
		auto _context = std::reinterpret_pointer_cast<GraphicsContext_DX12>(context);
		impl->renderTarget = std::reinterpret_pointer_cast<FrameBuffer_DX12>(target);

		UINT backbufferIdx = impl->renderTarget->GetCurrentBufferIndex();

		{
			D3D12_RESOURCE_BARRIER barrier = {};
			barrier.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
			barrier.Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;
			barrier.Transition.pResource = impl->renderTarget->GetCurrentBackBuffer();
			barrier.Transition.StateBefore = D3D12_RESOURCE_STATE_PRESENT;
			barrier.Transition.StateAfter = D3D12_RESOURCE_STATE_RENDER_TARGET;
			barrier.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
			_context->commandList->ResourceBarrier(1, &barrier);
		}


		D3D12_VIEWPORT viewport = { 0.0f, 0.0f, static_cast<float>(impl->monitorDim.x) , static_cast<float>(impl->monitorDim.y), 0.f, 1.f };
		D3D12_RECT scissorRect = { 0,0,impl->monitorDim.x, impl->monitorDim.y };
		_context->commandList->RSSetViewports(1, &viewport);
		_context->commandList->RSSetScissorRects(1, &scissorRect);

		auto handle = impl->renderTarget->GetRTVHandle(); // need to hold for a second since this returns a temporary, l-value error
		_context->commandList->OMSetRenderTargets(1, &handle, FALSE, nullptr);
	}

	void RendererBackend_DX12::DrawIndexedInstanced(const uint& indicesPerInstance, const uint& instanceCount, const uint& startIndex, const uint& startVertex, const uint& startInstance)
	{
		auto _context = std::reinterpret_pointer_cast<GraphicsContext_DX12>(context);
		_context->commandList->DrawIndexedInstanced(indicesPerInstance, instanceCount, startIndex, startVertex, startInstance);
	}

	void RendererBackend_DX12::DrawInstanced(const uint& vertsPerInstance, const uint& instanceCount, const uint& startVertex, const uint& startInstance)
	{
		auto _context = std::reinterpret_pointer_cast<GraphicsContext_DX12>(context);
		_context->commandList->DrawInstanced(vertsPerInstance, instanceCount, startVertex, startInstance);
	}

	void RendererBackend_DX12::CopySceneCutout(SwapChainRef swapChain, FrameBufferRef scene)
	{
		auto _context = std::reinterpret_pointer_cast<GraphicsContext_DX12>(context);
		impl->swapChains.push_back(std::reinterpret_pointer_cast<SwapChain_DX12>(swapChain));
		auto* dst = impl->swapChains.back()->GetCurrentBackBuffer();

		{
			D3D12_RESOURCE_BARRIER barrier = {};
			barrier.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
			barrier.Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;
			barrier.Transition.pResource = impl->renderTarget->GetCurrentBackBuffer();
			barrier.Transition.StateBefore = D3D12_RESOURCE_STATE_RENDER_TARGET;
			barrier.Transition.StateAfter = D3D12_RESOURCE_STATE_COPY_SOURCE;
			barrier.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
			_context->commandList->ResourceBarrier(1, &barrier);
		}
		{
			D3D12_RESOURCE_BARRIER barrier = {};
			barrier.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
			barrier.Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;
			barrier.Transition.pResource = dst;
			barrier.Transition.StateBefore = D3D12_RESOURCE_STATE_PRESENT;
			barrier.Transition.StateAfter = D3D12_RESOURCE_STATE_COPY_DEST;
			barrier.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
			_context->commandList->ResourceBarrier(1, &barrier);
		}

		D3D12_TEXTURE_COPY_LOCATION dstLoc = {};
		dstLoc.pResource = dst;
		dstLoc.Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
		dstLoc.SubresourceIndex = 0;

		D3D12_TEXTURE_COPY_LOCATION srcLoc = {};
		srcLoc.pResource = impl->renderTarget->GetCurrentBackBuffer();
		srcLoc.Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
		srcLoc.SubresourceIndex = 0;

		RECT w = impl->swapChains.back()->GetRect();
		const RECT& m = impl->monitorRect;

		LONG l = (std::max)(w.left, m.left);
		LONG t = (std::max)(w.top, m.top);
		LONG r = (std::min)(w.right, m.right);
		LONG b = (std::min)(w.bottom, m.bottom);
		if (r <= l || b <= t) return;   // the window isnt on this monitor, skip before any barriers

		// source box is relative to the scene target, origin is the monitors topleft
		D3D12_BOX box = { (UINT)(l - m.left), (UINT)(t - m.top), 0, (UINT)(r - m.left), (UINT)(b - m.top), 1 };
		UINT dstX = (UINT)(l - w.left);   // shift if the left edge was clipped
		UINT dstY = (UINT)(t - w.top);
		_context->commandList->CopyTextureRegion(&dstLoc, dstX, dstY, 0, &srcLoc, &box);

		{
			D3D12_RESOURCE_BARRIER barrier = {};
			barrier.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
			barrier.Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;
			barrier.Transition.pResource = impl->renderTarget->GetCurrentBackBuffer();
			barrier.Transition.StateBefore = D3D12_RESOURCE_STATE_COPY_SOURCE;
			barrier.Transition.StateAfter = D3D12_RESOURCE_STATE_RENDER_TARGET;
			barrier.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
			_context->commandList->ResourceBarrier(1, &barrier);
		}
		{
			D3D12_RESOURCE_BARRIER barrier = {};
			barrier.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
			barrier.Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;
			barrier.Transition.pResource = dst;
			barrier.Transition.StateBefore = D3D12_RESOURCE_STATE_COPY_DEST;
			barrier.Transition.StateAfter = D3D12_RESOURCE_STATE_PRESENT;
			barrier.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
			_context->commandList->ResourceBarrier(1, &barrier);
		}
	}

	void RendererBackend_DX12::EndFrame()
	{
		auto _context = std::reinterpret_pointer_cast<GraphicsContext_DX12>(context);
		HRESULT hr;

		if (impl->renderTarget) {
			D3D12_RESOURCE_BARRIER b = {};
			b.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
			b.Transition.pResource = impl->renderTarget->GetCurrentBackBuffer();
			b.Transition.StateBefore = D3D12_RESOURCE_STATE_RENDER_TARGET;
			b.Transition.StateAfter = D3D12_RESOURCE_STATE_PRESENT;
			b.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
			_context->commandList->ResourceBarrier(1, &b);
		}

		hr = _context->commandList->Close();
		DFS_ASSERT(SUCCEEDED(hr));

		ID3D12CommandList* commandLists[] = { _context->commandList.get() };
		_context->commandQueue->ExecuteCommandLists(1, commandLists);

		// now present
		for (auto& sc : impl->swapChains)
		{
			sc->Present();
		}

		// Wait on the CPU for the GPU frame to finish
		const UINT64 currentFenceValue = ++impl->fenceVal;
		hr = _context->commandQueue->Signal(impl->fence.get(), currentFenceValue);

		if (impl->fence->GetCompletedValue() < currentFenceValue) {
			hr = impl->fence->SetEventOnCompletion(currentFenceValue, impl->fenceEvent);
			WaitForSingleObject(impl->fenceEvent, INFINITE);
		}

		//ID3D12InfoQueue* iq = nullptr;
		//_context->device->QueryInterface(IID_PPV_ARGS(&iq));
		//UINT64 n = iq->GetNumStoredMessages();
		//for (UINT64 i{}; i < n; i++)
		//{
		//	SIZE_T len = 0;
		//	iq->GetMessage(i, nullptr, &len);
		//	auto* msg = (D3D12_MESSAGE*)malloc(len);
		//	iq->GetMessage(i, msg, &len);
		//	DFS_DEBUG("... %s", msg->pDescription);
		//	free(msg);
		//}
	}

	std::shared_ptr<GraphicsContext> RendererBackend_DX12::GetContext()
	{
		return context;
	}
}