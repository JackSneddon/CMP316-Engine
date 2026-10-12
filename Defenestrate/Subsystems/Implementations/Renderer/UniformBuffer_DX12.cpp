#include "UniformBuffer_DX12.h"
#include "Defenestrate/macros.h"
#include "GraphicsContext_DX12.h"
#include "Defenestrate/Subsystems/Renderer/RenderCommand.h"

namespace Defenestrate
{
	UniformBuffer_DX12::UniformBuffer_DX12(const uint32_t& size, const uint32_t& binding, const BufferType& type)
	{
		auto device = RenderCommand::GetGraphicsContextAs<GraphicsContext_DX12>().lock()->GetDevice();
		HRESULT hr;

		const size_t bufferSize = ROUNDUP(size, 65536);
		slot = binding;
		bufferType = type; 

		// create heap
		D3D12_DESCRIPTOR_HEAP_DESC heapDesc = {};
		heapDesc.NumDescriptors = 1;
		heapDesc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV;
		heapDesc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE;

		hr = device.lock()->CreateDescriptorHeap(&heapDesc, IID_PPV_ARGS(&heap));
		DFS_ASSERT(SUCCEEDED(hr));


		// create buffer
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
		desc.Format = DXGI_FORMAT_UNKNOWN;
		desc.SampleDesc.Count = 1;
		desc.SampleDesc.Quality = 0;
		desc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
		desc.Flags = D3D12_RESOURCE_FLAG_NONE;

		hr = device.lock()->CreateCommittedResource(&heapProps, D3D12_HEAP_FLAG_NONE, &desc, D3D12_RESOURCE_STATE_GENERIC_READ, nullptr, IID_PPV_ARGS(&buffer));
		DFS_ASSERT(SUCCEEDED(hr));

		D3D12_CONSTANT_BUFFER_VIEW_DESC cbvDesc = {};
		cbvDesc.BufferLocation = buffer->GetGPUVirtualAddress();
		cbvDesc.SizeInBytes = bufferSize;

		device.lock()->CreateConstantBufferView(&cbvDesc, heap->GetCPUDescriptorHandleForHeapStart());
	}

	UniformBuffer_DX12::~UniformBuffer_DX12()
	{
		buffer->Release();
		heap->Release();
	}

	void UniformBuffer_DX12::Bind()
	{
		switch (bufferType)
		{
		case BufferType::ConstantBuffer:
			RenderCommand::GetGraphicsContextAs<GraphicsContext_DX12>().lock()->GetCommandList().lock()->SetGraphicsRootConstantBufferView(slot, buffer->GetGPUVirtualAddress());
			break;
		case BufferType::ShaderResource:
			RenderCommand::GetGraphicsContextAs<GraphicsContext_DX12>().lock()->GetCommandList().lock()->SetGraphicsRootShaderResourceView(slot, buffer->GetGPUVirtualAddress());
			break;
		case BufferType::UnorderedAccess:
			RenderCommand::GetGraphicsContextAs<GraphicsContext_DX12>().lock()->GetCommandList().lock()->SetGraphicsRootUnorderedAccessView(slot, buffer->GetGPUVirtualAddress());
			break;
		}

	}

	void UniformBuffer_DX12::Unbind()
	{
		// dx12 not do that
	}

	void UniformBuffer_DX12::SetData(const void* data, const uint32_t& size, const uint32_t& offset)
	{
		HRESULT hr;
		UINT8* mappedData = nullptr;
		D3D12_RANGE readRange = { 0,0 }; // not reading on the CPU
		hr = buffer->Map(0, &readRange, reinterpret_cast<void**>(&mappedData));
		DFS_ASSERT(SUCCEEDED(hr));
		memcpy(mappedData+offset, data, size);
		buffer->Unmap(0, nullptr);

	}

	void UniformBuffer_DX12::SetData(const uint32_t& size, const uint32_t& offset, std::function<void(void*)> writer)
	{
		HRESULT hr;
		UINT8* mappedData = nullptr;
		D3D12_RANGE readRange = { 0,0 }; // not reading on the CPU
		hr = buffer->Map(0, &readRange, reinterpret_cast<void**>(&mappedData));
		DFS_ASSERT(SUCCEEDED(hr));
		writer(mappedData + offset);
		buffer->Unmap(0, nullptr);
	}
}