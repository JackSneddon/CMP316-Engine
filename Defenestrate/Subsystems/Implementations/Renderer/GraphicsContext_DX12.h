#include "Defenestrate/Subsystems/Renderer/GraphicsContext.h"
#include <d3d12.h>
#include <dxgi1_6.h>

namespace Defenestrate
{
	class GraphicsContext_DX12 final : public GraphicsContext
	{
		friend class RendererBackend_DX12;
	public:
		GraphicsContext_DX12();
		virtual ~GraphicsContext_DX12();

		virtual void Init() final override;
		virtual void SwapBuffers() final override;

		std::weak_ptr<ID3D12Device> GetDevice();
		std::weak_ptr<ID3D12CommandQueue> GetCommandQueue();
		std::weak_ptr<ID3D12GraphicsCommandList> GetCommandList();
		std::shared_ptr<ID3D12CommandAllocator> GetAllocator();
		std::weak_ptr<IDXGIFactory4> GetFactory();

	protected:
		std::shared_ptr<ID3D12Device> device = nullptr;
		std::shared_ptr<ID3D12CommandQueue> commandQueue = nullptr;
		std::shared_ptr<ID3D12GraphicsCommandList> commandList = nullptr;
		std::shared_ptr<ID3D12CommandAllocator> commandAllocator = nullptr;
		std::shared_ptr<IDXGIFactory4> factory = nullptr;
	};
}