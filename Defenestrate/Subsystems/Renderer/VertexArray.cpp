#include "VertexArray.h"
#include "Defenestrate/Subsystems/Renderer/RendererBackend.h"

#include "Defenestrate/Subsystems/Implementations/Renderer/VertexArray_DX12.h"

namespace Defenestrate
{
	VertexArrayRef VertexArray::CreateVertexArray()
	{
		switch (RendererBackend::GetAPI())
		{
		case RendererBackend::API::DX12:
			return std::make_shared<VertexArray_DX12>();
			break;
		default:
			DFS_ASSERT_MSG(false, "Tried to create a vertex array with an unsuported rendering backend selected!");
			return nullptr;
			break;
		}
	}
}