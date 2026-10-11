#pragma once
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

//#ifndef GRAPHICS_CONSTANTS
//#define GRAPHICS_CONSTANTS
//	namespace GraphicsConstants
//	{
//		size_t DEFAULT_RESOURCE_ALIGNMENT = D3D12_DEFAULT_RESOURCE_PLACEMENT_ALIGNMENT;
//		size_t SMALL_RESOURCE_ALIGNMENT = D3D12_SMALL_RESOURCE_PLACEMENT_ALIGNMENT;
//		size_t MSAA_RESOURCE_ALIGNMENT = D3D12_DEFAULT_MSAA_RESOURCE_PLACEMENT_ALIGNMENT;
//		size_t SMALL_MSAA_RESOURCE_ALIGNMENT = D3D12_SMALL_MSAA_RESOURCE_PLACEMENT_ALIGNMENT;
//		size_t CONSTANT_BUFFER_ALIGNMENT = D3D12_CONSTANT_BUFFER_DATA_PLACEMENT_ALIGNMENT;
//		size_t BUFFER_ALIGNMENT = 4;
//		size_t RAYTRACING_STRUCT_ALIGNMENT = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BYTE_ALIGNMENT;
//		size_t RAYTRACING_TLAS_INSTANCE_DESC_ALIGNMENT = D3D12_RAYTRACING_INSTANCE_DESCS_BYTE_ALIGNMENT;
//
//		size_t RAYTRACING_SHADER_TABLE_ALIGNMENT = D3D12_RAYTRACING_SHADER_TABLE_BYTE_ALIGNMENT;
//		size_t RAYTRACING_SHADER_TABLE_SHADER_ID_ALIGNMENT = D3D12_RAYTRACING_SHADER_RECORD_BYTE_ALIGNMENT;
//		size_t RAYTRACING_SHADER_TABLE_RECORD_ALIGNMENT = D3D12_RAYTRACING_SHADER_RECORD_BYTE_ALIGNMENT;
//	}
//#endif
}