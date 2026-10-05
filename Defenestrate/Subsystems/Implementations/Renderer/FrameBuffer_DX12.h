#include "Defenestrate/Subsystems/Renderer/FrameBuffer.h"

namespace Defenestrate
{
	class FrameBuffer_DX12 final : public FrameBuffer
	{
	public:
		FrameBuffer_DX12(const FrameBufferSpec& spec);
		virtual ~FrameBuffer_DX12();
	};
}