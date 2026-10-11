#pragma once
#include "Defenestrate/common.h"

namespace Defenestrate
{
	class GraphicsContext
	{
	public:
		virtual ~GraphicsContext() = default;

		virtual void Init() = 0;
		virtual void SwapBuffers() = 0;

		static std::shared_ptr<GraphicsContext> CreateContext();
	};

	namespace GraphicsConstants
	{
		size_t DEFAULT_RESOURCE_ALIGNMENT;
		size_t SMALL_RESOURCE_ALIGNMENT;
		size_t MSAA_RESOURCE_ALIGNMENT;
		size_t SMALL_MSAA_RESOURCE_ALIGNMENT;
		size_t CONSTANT_BUFFER_ALIGNMENT;
		size_t BUFFER_ALIGNMENT;
		size_t RAYTRACING_STRUCT_ALIGNMENT;
		size_t RAYTRACING_TLAS_INSTANCE_DESC_ALIGNMENT;

		size_t RAYTRACING_SHADER_TABLE_ALIGNMENT;
		size_t RAYTRACING_SHADER_TABLE_SHADER_ID_ALIGNMENT;
		size_t RAYTRACING_SHADER_TABLE_RECORD_ALIGNMENT;

	}
}