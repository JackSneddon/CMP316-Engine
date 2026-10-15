#include "RendererBackend_DX12.h"
#include "Defenestrate/Platform/PlatformWindows.h"
#include "Defenestrate/Subsystems/Implementations/Renderer/GraphicsContext_DX12.h"
#include "FrameBuffer_DX12.h"
#include "SwapChain_DX12.h"

#include <d3d12.h>
#include <dxgi1_6.h>
#include <d3dcompiler.h>

#include "imgui.h"
#include "imgui_impl_win32.h"
#include "imgui_impl_dx12.h"

//#define USE_DEBUG_LAYER

namespace Defenestrate
{


	struct RendererBackend_DX12::Impl
	{
		std::unique_ptr<ID3D12Fence> fence = nullptr;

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
		ImGui_ImplDX12_Shutdown();
		ImGui_ImplWin32_Shutdown();
		ImGui::DestroyContext();
	}

	void RendererBackend_DX12::Init(std::shared_ptr<Platform> platformPtr)
	{
		platform = platformPtr;
		HRESULT hr;
		context = GraphicsContext::CreateContext();
		auto _context = std::reinterpret_pointer_cast<GraphicsContext_DX12>(context);

#ifdef USE_DEBUG_LAYER
		ID3D12Debug* debug = nullptr;
		if (SUCCEEDED(D3D12GetDebugInterface(IID_PPV_ARGS(&debug))))
			debug->EnableDebugLayer();
#endif // USE_DEBUG_LAYER


		// create device, virtual GPU representation
		ID3D12Device* device = nullptr;
		hr = D3D12CreateDevice(nullptr, D3D_FEATURE_LEVEL_11_0, IID_PPV_ARGS(&device));
		_context->device.reset(device);

		/*ID3D12InfoQueue* iq = nullptr;
		if (SUCCEEDED(device->QueryInterface(IID_PPV_ARGS(&iq)))) {
			iq->SetBreakOnSeverity(D3D12_MESSAGE_SEVERITY_ERROR, TRUE);
		}*/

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


		// Setup Dear ImGui context
		IMGUI_CHECKVERSION();
		ImGui::CreateContext();
		ImGuiIO& io = ImGui::GetIO();

		// Setup Platform/Renderer backends
		ImGui_ImplDX12_InitInfo init_info = {};
		init_info.Device = device;
		init_info.CommandQueue = commandQueue;
		init_info.NumFramesInFlight = 1;
		init_info.RTVFormat = DXGI_FORMAT_R8G8B8A8_UNORM;

		// Allocating SRV descriptors (for textures) is up to the application, so we provide callbacks.
		// The example_win32_directx12/main.cpp application include a simple free-list based allocator.
		//init_info.SrvDescriptorHeap = YOUR_SRV_DESC_HEAP;
		//init_info.SrvDescriptorAllocFn = [](ImGui_ImplDX12_InitInfo*, D3D12_CPU_DESCRIPTOR_HANDLE* out_cpu_handle, D3D12_GPU_DESCRIPTOR_HANDLE* out_gpu_handle) { return YOUR_ALLOCATOR_FUNCTION_FOR_SRV_DESCRIPTORS(...); };
		//init_info.SrvDescriptorFreeFn = [](ImGui_ImplDX12_InitInfo*, D3D12_CPU_DESCRIPTOR_HANDLE cpu_handle, D3D12_GPU_DESCRIPTOR_HANDLE gpu_handle) { return YOUR_FREE_FUNCTION_FOR_SRV_DESCRIPTORS(...); };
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

#ifdef USE_DEBUG_LAYER

		ID3D12InfoQueue* iq = nullptr;
		_context->device->QueryInterface(IID_PPV_ARGS(&iq));
		UINT64 n = iq->GetNumStoredMessages();
		for (UINT64 i{}; i < n; i++)
		{
			SIZE_T len = 0;
			iq->GetMessage(i, nullptr, &len);
			auto* msg = (D3D12_MESSAGE*)malloc(len);
			iq->GetMessage(i, msg, &len);
			DFS_DEBUG("... %s", msg->pDescription);
			free(msg);
		}
#endif
	}

	void RendererBackend_DX12::BeginUI()
	{
		ImGui_ImplDX12_NewFrame();
		ImGui_ImplWin32_NewFrame();
		ImGui::NewFrame();
		ImGui::ShowDemoWindow();
	}

	void RendererBackend_DX12::EndUI()
	{
		ImGui::Render();
		ImGui_ImplDX12_RenderDrawData(ImGui::GetDrawData(), std::reinterpret_pointer_cast<GraphicsContext_DX12>(context)->commandList.get());
	}

	std::shared_ptr<GraphicsContext> RendererBackend_DX12::GetContext()
	{
		return context;
	}

}