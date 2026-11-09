#pragma once
#include "Defenestrate/Subsystems/Renderer/FrameBuffer.h"
#include <d3d12.h>
#include <dxgi1_6.h>
#include <wrl.h>

using Microsoft::WRL::ComPtr;
namespace Defenestrate
{
	class FrameBuffer_DX12 final : public FrameBuffer
	{
		friend class SwapChain_DX12;
	public:
		FrameBuffer_DX12(const FrameBufferSpec& spec);
		virtual ~FrameBuffer_DX12();

		virtual void Bind() final override;
		virtual void Unbind() final override;

		virtual void Clear(const float4& colour) final override;

		virtual void CreateRenderTargets(SwapChain* swapChain) final override;
		virtual void CreateOffscreenRenderTargets(const uint2& dim) final override;
		virtual unsigned int GetCurrentBufferIndex() final override;

		ID3D12Resource* GetCurrentBackBuffer();
		D3D12_CPU_DESCRIPTOR_HANDLE GetRTVHandle();

		virtual const FrameBufferSpec& GetSpec() const final override;

	private:
		void SetCurrentIndex(UINT index) { idx = index; };

	private:
		FrameBufferSpec spec;
		ComPtr<ID3D12DescriptorHeap> rtvHeap = nullptr;
		ComPtr<ID3D12DescriptorHeap> dsvHeap = nullptr;
		std::vector<ComPtr<ID3D12Resource>> renderTargets;
		ComPtr<ID3D12Resource> DSV;
		UINT idx = 0;
		UINT incrSize = 0;
		uint2 dim;
	};
}