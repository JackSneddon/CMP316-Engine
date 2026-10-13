#pragma once
#include "Defenestrate/common.h"
#include "Defenestrate/types.h"
#include "Pipeline.h"

namespace Defenestrate
{
	class SwapChain; // forward decl

	struct FrameBufferTextureSpec
	{
		FrameBufferTextureSpec() = default;
		FrameBufferTextureSpec(DataFormat format) : textureFormat(format) {}

		DataFormat textureFormat = DataFormat::UNKNOWN;
	};

	struct FrameBufferAttachSpec
	{
		FrameBufferAttachSpec() = default;
		FrameBufferAttachSpec(std::initializer_list<FrameBufferTextureSpec> attachments) : attachments(attachments) {}

		std::vector<FrameBufferTextureSpec> attachments;
	};

	struct FrameBufferSpec
	{
		uint2 dimensions;
		FrameBufferAttachSpec attachments;
		uint32_t sampleCount = 1;

		bool hasDSV = false;
		bool swapchainTarget = false;
	};

	class FrameBuffer
	{
		using FrameBufferRef = std::shared_ptr<FrameBuffer>;
	public:
		virtual ~FrameBuffer() = default;

		virtual void Bind() = 0;
		virtual void Unbind() = 0;

		virtual void Clear(const float4& colour) = 0;

		virtual void CreateRenderTargets(SwapChain* swapChain) = 0;
		virtual void CreateOffscreenRenderTargets(const uint2& dim) = 0;
		virtual unsigned int GetCurrentBufferIndex() =0;

		virtual const FrameBufferSpec& GetSpec() const = 0;

		static FrameBufferRef CreateBuffer(const FrameBufferSpec& spec);
	};
	using FrameBufferRef = std::shared_ptr<FrameBuffer>;
}