#pragma once
#include "Defenestrate/Subsystems/Renderer/VertexArray.h"

namespace Defenestrate
{
	class VertexArray_DX12 final : public VertexArray
	{
	public:
		VertexArray_DX12();
		virtual ~VertexArray_DX12() = default;
	};
}