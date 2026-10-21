#pragma once
#include "Defenestrate/Subsystems/Renderer/Texture.h"
#include <SDL3_image/SDL_image.h>
#include <d3d12.h>
#include <dxgi1_6.h>

namespace Defenestrate
{
	class Texture_DX12 final : public Texture
	{
		friend class RendererBackend_DX12;
	public:
		Texture_DX12(const TextureDescription& desc);
		DEFAULT_COPY_MOVE(Texture_DX12)
		virtual ~Texture_DX12();

		static ID3D12DescriptorHeap* Heap() { return heap; };
	protected:
		ID3D12Resource* tex;
		ID3D12Resource* upload;

		inline static bool firstTextureCreated = false;
		inline static std::vector<uint32_t> freelist = {};
		inline static uint32_t next = 0;
		inline static uint32_t capacity = 65536;
		inline static uint32_t increment = 0;
		inline static D3D12_CPU_DESCRIPTOR_HANDLE cpuStart = {};
		inline static ID3D12DescriptorHeap* heap = nullptr;
		inline static uint32_t numTextures = 0;
		static void Init();
	};
}