#include "Defenestrate/Subsystems/Renderer/Shader.h"

namespace Defenestrate
{
	class Shader_DX12 final : public Shader
	{
		Shader_DX12(const std::string&& path);
		virtual ~Shader_DX12() = default;
	};
}