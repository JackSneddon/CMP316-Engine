#include "GraphicsContext_DX12.h"

namespace Defenestrate
{
	GraphicsContext_DX12::GraphicsContext_DX12()
	{
	}
	GraphicsContext_DX12::~GraphicsContext_DX12()
	{
	}

	void GraphicsContext_DX12::Init()
	{
	}

	ComPtr<ID3D12Device> GraphicsContext_DX12::GetDevice()
	{
		return device;
	}
	ComPtr<ID3D12CommandQueue> GraphicsContext_DX12::GetCommandQueue()
	{
		return commandQueue;
	}
	ComPtr<ID3D12GraphicsCommandList> GraphicsContext_DX12::GetCommandList()
	{
		return commandList;
	}
	ComPtr<ID3D12CommandAllocator> GraphicsContext_DX12::GetAllocator()
	{
		return commandAllocator;
	}
	ComPtr<IDXGIFactory4> GraphicsContext_DX12::GetFactory()
	{
		return factory;
	}
}