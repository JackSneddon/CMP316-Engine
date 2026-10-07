#include "Buffer_DX12.h"
#include "GraphicsContext_DX12.h"
#include "Defenestrate/Subsystems/Renderer/RenderCommand.h"

namespace Defenestrate
{
	VertexBuffer_DX12::VertexBuffer_DX12(const uint32_t& count)
	{
		auto device = RenderCommand::GetGraphicsContextAs<GraphicsContext_DX12>().lock()->GetDevice();

		const UINT64 bufferSize = static_cast<UINT64>(count) * sizeof(uint32_t);

		// upload heap
		D3D12_HEAP_PROPERTIES heapProps = {};
		heapProps.Type = D3D12_HEAP_TYPE_UPLOAD;
		heapProps.CPUPageProperty = D3D12_CPU_PAGE_PROPERTY_UNKNOWN;
		heapProps.MemoryPoolPreference = D3D12_MEMORY_POOL_UNKNOWN;
		heapProps.CreationNodeMask = 1;
		heapProps.VisibleNodeMask = 1;

		D3D12_RESOURCE_DESC desc = {};
		desc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
		desc.Alignment = 0;
		desc.Width = bufferSize;
		desc.Height = 1;
		desc.DepthOrArraySize = 1;
		desc.MipLevels = 1;
		desc.Format = DXGI_FORMAT_R32G32B32_FLOAT;
		desc.SampleDesc.Count = 1;
		desc.SampleDesc.Quality = 0;
		desc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
		desc.Flags = D3D12_RESOURCE_FLAG_NONE;

		HRESULT hr = device.lock()->CreateCommittedResource(
			&heapProps,
			D3D12_HEAP_FLAG_NONE,
			&desc,
			D3D12_RESOURCE_STATE_GENERIC_READ,
			nullptr,
			IID_PPV_ARGS(&vertexBuffer)
		);
		DFS_ASSERT(SUCCEEDED(hr));

		// copy data into buffer
		void* mapped = nullptr;
		D3D12_RANGE readRange = { 0, 0 };
		hr = vertexBuffer->Map(0, &readRange, &mapped);
		DFS_ASSERT(SUCCEEDED(hr));
		
		vertexBuffer->Unmap(0, nullptr);

		// view
		view.BufferLocation = vertexBuffer->GetGPUVirtualAddress();
		view.SizeInBytes = static_cast<UINT>(bufferSize);
		view.StrideInBytes = static_cast <UINT>(sizeof(float) * 3);
	}

	VertexBuffer_DX12::VertexBuffer_DX12(float* vertices, const uint32_t& count)
	{
		auto device = RenderCommand::GetGraphicsContextAs<GraphicsContext_DX12>().lock()->GetDevice();

		const UINT64 bufferSize = static_cast<UINT64>(count) * sizeof(uint32_t);

		// upload heap
		D3D12_HEAP_PROPERTIES heapProps = {};
		heapProps.Type = D3D12_HEAP_TYPE_UPLOAD;
		heapProps.CPUPageProperty = D3D12_CPU_PAGE_PROPERTY_UNKNOWN;
		heapProps.MemoryPoolPreference = D3D12_MEMORY_POOL_UNKNOWN;
		heapProps.CreationNodeMask = 1;
		heapProps.VisibleNodeMask = 1;

		D3D12_RESOURCE_DESC desc = {};
		desc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
		desc.Alignment = 0;
		desc.Width = bufferSize;
		desc.Height = 1;
		desc.DepthOrArraySize = 1;
		desc.MipLevels = 1;
		desc.Format = DXGI_FORMAT_R32G32B32_FLOAT;
		desc.SampleDesc.Count = 1;
		desc.SampleDesc.Quality = 0;
		desc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
		desc.Flags = D3D12_RESOURCE_FLAG_NONE;

		HRESULT hr = device.lock()->CreateCommittedResource(
			&heapProps,
			D3D12_HEAP_FLAG_NONE,
			&desc,
			D3D12_RESOURCE_STATE_GENERIC_READ,
			nullptr,
			IID_PPV_ARGS(&vertexBuffer)
		);
		DFS_ASSERT(SUCCEEDED(hr));

		// copy data into buffer
		void* mapped = nullptr;
		D3D12_RANGE readRange = { 0, 0 };
		hr = vertexBuffer->Map(0, &readRange, &mapped);
		DFS_ASSERT(SUCCEEDED(hr));
		memcpy(mapped, vertices, static_cast<size_t>(bufferSize));
		vertexBuffer->Unmap(0, nullptr);

		// view
		view.BufferLocation = vertexBuffer->GetGPUVirtualAddress();
		view.SizeInBytes = static_cast<UINT>(bufferSize);
		view.StrideInBytes = static_cast <UINT>(sizeof(float) * 3);
	}

	VertexBuffer_DX12::~VertexBuffer_DX12()
	{
		vertexBuffer->Release();
		delete vertexBuffer;
	}

	void VertexBuffer_DX12::Bind()
	{
		auto cmdList = RenderCommand::GetGraphicsContextAs<GraphicsContext_DX12>().lock()->GetCommandList();
		cmdList.lock()->IASetVertexBuffers(0,1,&view);
	}

	void VertexBuffer_DX12::Unbind()
	{
		// don't explicitly unbind in DX12
	}

	const BufferLayout& VertexBuffer_DX12::GetLayout() const
	{
		return layout;
	}

	void VertexBuffer_DX12::SetLayout(const BufferLayout& layout)
	{
		this->layout = layout;
	}







	IndexBuffer_DX12::IndexBuffer_DX12(uint32_t* indices, const uint32_t& count)
	{
		this->count = count;
		auto device = RenderCommand::GetGraphicsContextAs<GraphicsContext_DX12>().lock()->GetDevice();

		const UINT64 bufferSize = static_cast<UINT64>(count) * sizeof(uint32_t);

		// upload heap
		D3D12_HEAP_PROPERTIES heapProps = {};
		heapProps.Type = D3D12_HEAP_TYPE_UPLOAD;
		heapProps.CPUPageProperty = D3D12_CPU_PAGE_PROPERTY_UNKNOWN;
		heapProps.MemoryPoolPreference = D3D12_MEMORY_POOL_UNKNOWN;
		heapProps.CreationNodeMask = 1;
		heapProps.VisibleNodeMask = 1;

		D3D12_RESOURCE_DESC desc = {};
		desc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
		desc.Alignment = 0;
		desc.Width = bufferSize;
		desc.Height = 1;
		desc.DepthOrArraySize = 1;
		desc.MipLevels = 1;
		desc.Format = DXGI_FORMAT_R8_UINT;
		desc.SampleDesc.Count = 1;
		desc.SampleDesc.Quality = 0;
		desc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
		desc.Flags = D3D12_RESOURCE_FLAG_NONE;

		HRESULT hr = device.lock()->CreateCommittedResource(
			&heapProps,
			D3D12_HEAP_FLAG_NONE,
			&desc,
			D3D12_RESOURCE_STATE_GENERIC_READ,
			nullptr,
			IID_PPV_ARGS(&indexBuffer)
		);
		DFS_ASSERT(SUCCEEDED(hr));

		// copy data into buffer
		void* mapped = nullptr;
		D3D12_RANGE readRange = { 0, 0 };
		hr = indexBuffer->Map(0, &readRange, &mapped);
		DFS_ASSERT(SUCCEEDED(hr));
		memcpy(mapped, indices, static_cast<size_t>(bufferSize));
		indexBuffer->Unmap(0, nullptr);

		// view
		view.BufferLocation = indexBuffer->GetGPUVirtualAddress();
		view.SizeInBytes = static_cast<UINT>(bufferSize);
		view.Format = DXGI_FORMAT_R32_UINT;
	}

	IndexBuffer_DX12::~IndexBuffer_DX12()
	{
		indexBuffer->Release();
		delete indexBuffer;
	}

	void IndexBuffer_DX12::Bind() const
	{
		auto cmdList = RenderCommand::GetGraphicsContextAs<GraphicsContext_DX12>().lock()->GetCommandList();
		cmdList.lock()->IASetIndexBuffer(&view);
	}

	void IndexBuffer_DX12::Unbind() const
	{
		// you don't explicitly unbind buffers in DX12
	}

	uint32_t IndexBuffer_DX12::GetCount() const
	{
		return count;
	}
}