#include "Shader.h"
#include "Defenestrate/Subsystems/Renderer/RendererBackend.h"

#include "Defenestrate/Subsystems/Implementations/Renderer/Shader_DX12.h"

namespace Defenestrate
{
	std::shared_ptr<Shader> Shader::CreateShader(const std::string&& path)
	{
		switch (RendererBackend::GetAPI())
		{
		case RendererBackend::API::DX12:
			return std::make_unique<Shader_DX12>(path);
			break;
		default:
			DFS_ASSERT_MSG(false, "Tried to create a shader with an unsuported rendering backend selected!");
			return nullptr;
			break;
		}
	}
}