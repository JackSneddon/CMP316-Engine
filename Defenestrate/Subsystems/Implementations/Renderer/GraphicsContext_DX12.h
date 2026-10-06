#include "Defenestrate/Subsystems/Renderer/GraphicsContext.h"

namespace Defenestrate
{
	class GraphicsContext_DX12 final : public GraphicsContext
	{
	public:
		GraphicsContext_DX12(void* window);
		virtual ~GraphicsContext_DX12();

		virtual void Init() final override;
		virtual void SwapBuffers() final override;
	};
}