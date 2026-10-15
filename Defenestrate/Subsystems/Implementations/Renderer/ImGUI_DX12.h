#pragma once
#include <d3d12.h>
#include <dxgi1_6.h>
#include <d3dcompiler.h>

#include "imgui.h"
#include "imgui_impl_win32.h"
#include "imgui_impl_dx12.h"
#include "GraphicsContext_DX12.h"

namespace Defenestrate
{
	class ImGUI_DX12
	{
		friend class RendererBackend_DX12;
	private:
		void Init(std::shared_ptr<GraphicsContext_DX12> ctx);

		struct ImGUI_Allocator_DX12
		{
			ID3D12DescriptorHeap* Heap = nullptr;
			D3D12_DESCRIPTOR_HEAP_TYPE  HeapType = D3D12_DESCRIPTOR_HEAP_TYPE_NUM_TYPES;
			D3D12_CPU_DESCRIPTOR_HANDLE HeapStartCpu;
			D3D12_GPU_DESCRIPTOR_HANDLE HeapStartGpu;
			UINT                        HeapHandleIncrement;
			ImVector<int>               FreeIndices;

			void Create(ID3D12Device* device, ID3D12DescriptorHeap* heap);
			void Destroy();
			void Alloc(D3D12_CPU_DESCRIPTOR_HANDLE* out_cpu_desc_handle, D3D12_GPU_DESCRIPTOR_HANDLE* out_gpu_desc_handle);
			void Free(D3D12_CPU_DESCRIPTOR_HANDLE out_cpu_desc_handle, D3D12_GPU_DESCRIPTOR_HANDLE out_gpu_desc_handle);
		};
	public:
		ImGUI_DX12() = default;
		~ImGUI_DX12();

	private:
		std::shared_ptr<GraphicsContext_DX12> context;

		ID3D12DescriptorHeap* srvDescHeap;
		static ImGUI_Allocator_DX12 imguiAllocator;
	};
}