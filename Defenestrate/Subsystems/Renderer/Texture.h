#pragma once
#include "Defenestrate/common.h"
#include "Defenestrate/macros.h"
#include "Defenestrate/types.h"
#include "Pipeline.h"

namespace Defenestrate
{
	struct TextureDescription
	{
		DataFormat format = DataFormat::B8G8R8A8_UNORM;
		uint2 dimensions;
		uint depth = 1u;
		uint pitch = 0u;
		void* rawTexture = nullptr;
	};

	class Texture
	{
		using TextureRef = std::shared_ptr<Texture>;
	public:
		virtual ~Texture() = default;

		static TextureRef CreateTexture(const TextureDescription& desc);

	public:
		uint32_t heapIndex = 0;
	};
	using TextureRef = std::shared_ptr<Texture>;

}