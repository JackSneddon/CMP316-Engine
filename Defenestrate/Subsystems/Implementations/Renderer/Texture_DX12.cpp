#include "Texture_DX12.h"
#include "GraphicsContext_DX12.h"
#include "Defenestrate/Subsystems/Renderer/RenderCommand.h"

namespace Defenestrate
{
	Texture_DX12::Texture_DX12(const TextureDescription& desc)
	{
		if (!firstTextureCreated) Init();
		auto* sdlSurface = (SDL_Surface*)desc.rawTexture;
		auto device = RenderCommand::GetGraphicsContextAs<GraphicsContext_DX12>().lock()->GetDevice();
		auto commandList = RenderCommand::GetGraphicsContextAs<GraphicsContext_DX12>().lock()->GetCommandList();
		auto commandQueue = RenderCommand::GetGraphicsContextAs<GraphicsContext_DX12>().lock()->GetCommandQueue();
		HRESULT hr;

		D3D12_HEAP_PROPERTIES defaultHeap = { D3D12_HEAP_TYPE_DEFAULT };
		D3D12_RESOURCE_DESC td = {};
		td.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
		td.Width = desc.dimensions.x;
		td.Height = desc.dimensions.y;
		td.DepthOrArraySize = desc.depth;
		td.MipLevels = 1;
		td.Format = (DXGI_FORMAT)desc.format;
		td.SampleDesc.Count = 1;
		td.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;

		hr = device.lock()->CreateCommittedResource(&defaultHeap, D3D12_HEAP_FLAG_NONE, &td, D3D12_RESOURCE_STATE_COPY_DEST, nullptr, IID_PPV_ARGS(&tex));
		DFS_ASSERT(SUCCEEDED(hr));

		// upload buffer
		D3D12_PLACED_SUBRESOURCE_FOOTPRINT footprint = {};
		UINT numRows = 0;
		UINT64 rowSize = 0;
		UINT64 totalBytes = 0;
		device.lock()->GetCopyableFootprints(&td, 0, 1, 0, &footprint, &numRows, &rowSize, &totalBytes);

		D3D12_HEAP_PROPERTIES uploadHeap = { D3D12_HEAP_TYPE_UPLOAD };
		D3D12_RESOURCE_DESC bd = {};
		bd.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
		bd.Width = totalBytes;
		bd.Height = 1;
		bd.DepthOrArraySize = 1;
		bd.MipLevels = 1;
		bd.SampleDesc.Count = 1;
		bd.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;

		hr = device.lock()->CreateCommittedResource(&uploadHeap, D3D12_HEAP_FLAG_NONE, &bd, D3D12_RESOURCE_STATE_GENERIC_READ, nullptr, IID_PPV_ARGS(&upload));
		DFS_ASSERT(SUCCEEDED(hr));

		// copy
		uint8_t* mapped = nullptr;
		upload->Map(0, nullptr, reinterpret_cast<void**>(&mapped));
		const uint8_t* src = static_cast<const uint8_t*>(sdlSurface->pixels);
		for (UINT row = 0; row < numRows; ++row)
		{
			std::memcpy(mapped + footprint.Offset + size_t(row) * footprint.Footprint.RowPitch, src + size_t(row) * desc.pitch , size_t(rowSize));
		}
		upload->Unmap(0, nullptr);

		// record copy transition
		D3D12_TEXTURE_COPY_LOCATION dst = {};
		dst.pResource = tex;
		dst.Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
		dst.SubresourceIndex = 0;

		D3D12_TEXTURE_COPY_LOCATION srcLoc = {};
		srcLoc.pResource = upload;
		srcLoc.Type = D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT;
		srcLoc.PlacedFootprint = footprint;

		ID3D12CommandAllocator* alloc = nullptr;
		ID3D12GraphicsCommandList* list = nullptr;
		device.lock()->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&alloc));
		device.lock()->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_DIRECT, alloc, nullptr, IID_PPV_ARGS(&list)); // starts in recording state

		list->CopyTextureRegion(&dst, 0, 0, 0, &srcLoc, nullptr);
		D3D12_RESOURCE_BARRIER b = {};
		b.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
		b.Transition.pResource = tex;
		b.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
		b.Transition.StateBefore = D3D12_RESOURCE_STATE_COPY_DEST;
		b.Transition.StateAfter = D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;
		list->ResourceBarrier(1, &b);
		list->Close();

		ID3D12CommandList* lists[] = { list };
		commandQueue.lock()->ExecuteCommandLists(1, lists);

		ID3D12Fence* fence = nullptr;
		device.lock()->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&fence));
		HANDLE ev = CreateEvent(nullptr, FALSE, FALSE, nullptr);
		commandQueue.lock()->Signal(fence, 1);
		fence->SetEventOnCompletion(1, ev);
		WaitForSingleObject(ev, INFINITE);
		CloseHandle(ev);

		fence->Release(); list->Release(); alloc->Release();
		upload->Release(); upload = nullptr; // safe now that the GPU has finished




		// make srv
		if (!freelist.empty())
		{
			auto i = freelist.back();
			freelist.pop_back();
			heapIndex = i;
		}
		else if (next >= capacity) { DFS_WARN("Texture Descriptor heap is full! stop adding textures!") return; }
		else { heapIndex = next++; }


		D3D12_SHADER_RESOURCE_VIEW_DESC srv = {};
		srv.Format = (DXGI_FORMAT)desc.format;
		srv.ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2D;
		srv.Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
		srv.Texture2D.MipLevels = 1;

		D3D12_CPU_DESCRIPTOR_HANDLE h = cpuStart;
		h.ptr += SIZE_T(heapIndex) * increment;
		device.lock()->CreateShaderResourceView(tex, &srv, h);

		numTextures++;
	}

	Texture_DX12::~Texture_DX12()
	{
		if(tex)tex->Release(); tex = nullptr;
		if(upload)upload->Release(); upload = nullptr;
		numTextures--;
		if (numTextures == 0)
		{
			firstTextureCreated = false;
			freelist = {};
			next = 0;
			increment = 0;
			cpuStart = {};
			heap->Release(); heap = nullptr;
		}
	}

	void Texture_DX12::Init()
	{
		auto device = RenderCommand::GetGraphicsContextAs<GraphicsContext_DX12>().lock()->GetDevice();
		HRESULT hr;

		D3D12_DESCRIPTOR_HEAP_DESC desc = {};
		desc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV;
		desc.NumDescriptors = capacity;
		desc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE;

		hr = device.lock()->CreateDescriptorHeap(&desc, IID_PPV_ARGS(&heap));
		DFS_ASSERT(SUCCEEDED(hr));

		firstTextureCreated = true;
		increment = device.lock()->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
		cpuStart = heap->GetCPUDescriptorHandleForHeapStart();
	}
}