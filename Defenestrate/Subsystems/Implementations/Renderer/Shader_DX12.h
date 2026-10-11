#pragma once
#include "Defenestrate/Subsystems/Renderer/Shader.h"

namespace Defenestrate
{
	class Shader_DX12 final : public Shader
	{
	public:
		Shader_DX12(const std::string& path);
		virtual ~Shader_DX12();

		virtual void Bind() const final override;
		virtual void Unbind() const final override;
	};
}