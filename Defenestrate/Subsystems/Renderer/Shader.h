#pragma once
#include "Defenestrate/common.h"
#include "Defenestrate/types.h"

namespace Defenestrate
{
	class Shader
	{
		using ShaderRef = std::shared_ptr<Shader>;
	public:
		virtual ~Shader() = default;

		virtual void Bind() const = 0;
		virtual void Unbind() const = 0;

		static ShaderRef CreateShader(const std::string& path);
	};
	using ShaderRef = std::shared_ptr<Shader>;
}