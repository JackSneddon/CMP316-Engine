#pragma once
#include "Defenestrate/common.h"
#include "Defenestrate/types.h"

namespace Defenestrate
{
	class Shader
	{
	public:
		virtual ~Shader() = default;

		virtual void Bind() const = 0;
		virtual void Unbind() const = 0;

		static std::shared_ptr<Shader> CreateShader(const std::string&& path);
	};
}