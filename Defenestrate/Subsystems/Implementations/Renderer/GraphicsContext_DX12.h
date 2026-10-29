#pragma once
#include "Defenestrate/Subsystems/Renderer/GraphicsContext.h"
#include <d3d12.h>
#include <dxgi1_6.h>
#include <wrl.h>

using Microsoft::WRL::ComPtr;
namespace Defenestrate
{
	class GraphicsContext_DX12 final : public GraphicsContext
	{
		friend class RendererBackend_DX12;
	public:
		GraphicsContext_DX12();
		virtual ~GraphicsContext_DX12();

		virtual void Init() final override;

		ComPtr<ID3D12Device> GetDevice();
		ComPtr<ID3D12CommandQueue> GetCommandQueue();
		ComPtr<ID3D12GraphicsCommandList> GetCommandList();
		ComPtr<ID3D12CommandAllocator> GetAllocator();
		ComPtr<IDXGIFactory4> GetFactory();

	protected:
		ComPtr<ID3D12Device> device = nullptr;
		ComPtr<ID3D12CommandQueue> commandQueue = nullptr;
		ComPtr<ID3D12GraphicsCommandList> commandList = nullptr;
		ComPtr<ID3D12CommandAllocator> commandAllocator = nullptr;
		ComPtr<IDXGIFactory4> factory = nullptr;
	};
}