#pragma once
#include "Defenestrate/Subsystems/Renderer/RendererBackend.h"

struct ID3D12Device; //forward decl
struct ID3D12CommandQueue;
struct ID3D12GraphicsCommandList;
struct IDXGIFactory4;

namespace Defenestrate
{
	class RendererBackend_DX12 final : public RendererBackend
	{
	public:
		RendererBackend_DX12();
		~RendererBackend_DX12();
		DISABLE_COPY_MOVE(RendererBackend_DX12)

	public:
		virtual void Init(WindowHandle windHandle, std::shared_ptr<Platform> platformPtr) override final;
		virtual void Clear(const float4& colour) override final;

		virtual void DrawIndexed() override final;

	public: // get DX12 components
		std::shared_ptr<ID3D12Device> GetDevice();
		std::shared_ptr<ID3D12CommandQueue> GetCommandQueue();
		std::shared_ptr<ID3D12GraphicsCommandList> GetCommandList();
		std::shared_ptr<IDXGIFactory4> GetFactory();
	private:
		struct Impl;
		std::unique_ptr<Impl> impl;

		std::shared_ptr<Platform> platform;
	};
}