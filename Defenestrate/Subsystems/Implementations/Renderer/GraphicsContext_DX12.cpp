#include "GraphicsContext_DX12.h"

namespace Defenestrate
{
	GraphicsContext_DX12::GraphicsContext_DX12()
	{
	}
	GraphicsContext_DX12::~GraphicsContext_DX12()
	{
		device->Release();
		commandQueue->Release();
		commandList->Release();
		factory->Release();
		commandAllocator->Release();
	}

	void GraphicsContext_DX12::Init()
	{
	}
	void GraphicsContext_DX12::SwapBuffers()
	{
	}

	std::weak_ptr<ID3D12Device> GraphicsContext_DX12::GetDevice()
	{
		return device;
	}
	std::weak_ptr<ID3D12CommandQueue> GraphicsContext_DX12::GetCommandQueue()
	{
		return commandQueue;
	}
	std::weak_ptr<ID3D12GraphicsCommandList> GraphicsContext_DX12::GetCommandList()
	{
		return commandList;
	}
	std::shared_ptr<ID3D12CommandAllocator> GraphicsContext_DX12::GetAllocator()
	{
		return commandAllocator;
	}
	std::weak_ptr<IDXGIFactory4> GraphicsContext_DX12::GetFactory()
	{
		return factory;
	}
}