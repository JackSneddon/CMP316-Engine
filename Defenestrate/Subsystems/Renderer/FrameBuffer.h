#pragma once
#include "Defenestrate/common.h"
#include "Defenestrate/types.h"

namespace Defenestrate
{
	class SwapChain; // forward decl
	enum class FrameBufferTextureFormat
	{
		DataFormat_UNKNOWN = 0,
		DataFormat_R32G32B32A32_TYPELESS = 1,
		DataFormat_R32G32B32A32_FLOAT = 2,
		DataFormat_R32G32B32A32_UINT = 3,
		DataFormat_R32G32B32A32_SINT = 4,
		DataFormat_R32G32B32_TYPELESS = 5,
		DataFormat_R32G32B32_FLOAT = 6,
		DataFormat_R32G32B32_UINT = 7,
		DataFormat_R32G32B32_SINT = 8,
		DataFormat_R16G16B16A16_TYPELESS = 9,
		DataFormat_R16G16B16A16_FLOAT = 10,
		DataFormat_R16G16B16A16_UNORM = 11,
		DataFormat_R16G16B16A16_UINT = 12,
		DataFormat_R16G16B16A16_SNORM = 13,
		DataFormat_R16G16B16A16_SINT = 14,
		DataFormat_R32G32_TYPELESS = 15,
		DataFormat_R32G32_FLOAT = 16,
		DataFormat_R32G32_UINT = 17,
		DataFormat_R32G32_SINT = 18,
		DataFormat_R32G8X24_TYPELESS = 19,
		DataFormat_D32_FLOAT_S8X24_UINT = 20,
		DataFormat_R32_FLOAT_X8X24_TYPELESS = 21,
		DataFormat_X32_TYPELESS_G8X24_UINT = 22,
		DataFormat_R10G10B10A2_TYPELESS = 23,
		DataFormat_R10G10B10A2_UNORM = 24,
		DataFormat_R10G10B10A2_UINT = 25,
		DataFormat_R11G11B10_FLOAT = 26,
		DataFormat_R8G8B8A8_TYPELESS = 27,
		DataFormat_R8G8B8A8_UNORM = 28,
		DataFormat_R8G8B8A8_UNORM_SRGB = 29,
		DataFormat_R8G8B8A8_UINT = 30,
		DataFormat_R8G8B8A8_SNORM = 31,
		DataFormat_R8G8B8A8_SINT = 32,
		DataFormat_R16G16_TYPELESS = 33,
		DataFormat_R16G16_FLOAT = 34,
		DataFormat_R16G16_UNORM = 35,
		DataFormat_R16G16_UINT = 36,
		DataFormat_R16G16_SNORM = 37,
		DataFormat_R16G16_SINT = 38,
		DataFormat_R32_TYPELESS = 39,
		DataFormat_D32_FLOAT = 40,
		DataFormat_R32_FLOAT = 41,
		DataFormat_R32_UINT = 42,
		DataFormat_R32_SINT = 43,
		DataFormat_R24G8_TYPELESS = 44,
		DataFormat_D24_UNORM_S8_UINT = 45,
		DataFormat_R24_UNORM_X8_TYPELESS = 46,
		DataFormat_X24_TYPELESS_G8_UINT = 47,
		DataFormat_R8G8_TYPELESS = 48,
		DataFormat_R8G8_UNORM = 49,
		DataFormat_R8G8_UINT = 50,
		DataFormat_R8G8_SNORM = 51,
		DataFormat_R8G8_SINT = 52,
		DataFormat_R16_TYPELESS = 53,
		DataFormat_R16_FLOAT = 54,
		DataFormat_D16_UNORM = 55,
		DataFormat_R16_UNORM = 56,
		DataFormat_R16_UINT = 57,
		DataFormat_R16_SNORM = 58,
		DataFormat_R16_SINT = 59,
		DataFormat_R8_TYPELESS = 60,
		DataFormat_R8_UNORM = 61,
		DataFormat_R8_UINT = 62,
		DataFormat_R8_SNORM = 63,
		DataFormat_R8_SINT = 64,
		DataFormat_A8_UNORM = 65,
		DataFormat_R1_UNORM = 66,
		DataFormat_R9G9B9E5_SHAREDEXP = 67,
		DataFormat_R8G8_B8G8_UNORM = 68,
		DataFormat_G8R8_G8B8_UNORM = 69,
		DataFormat_BC1_TYPELESS = 70,
		DataFormat_BC1_UNORM = 71,
		DataFormat_BC1_UNORM_SRGB = 72,
		DataFormat_BC2_TYPELESS = 73,
		DataFormat_BC2_UNORM = 74,
		DataFormat_BC2_UNORM_SRGB = 75,
		DataFormat_BC3_TYPELESS = 76,
		DataFormat_BC3_UNORM = 77,
		DataFormat_BC3_UNORM_SRGB = 78,
		DataFormat_BC4_TYPELESS = 79,
		DataFormat_BC4_UNORM = 80,
		DataFormat_BC4_SNORM = 81,
		DataFormat_BC5_TYPELESS = 82,
		DataFormat_BC5_UNORM = 83,
		DataFormat_BC5_SNORM = 84,
		DataFormat_B5G6R5_UNORM = 85,
		DataFormat_B5G5R5A1_UNORM = 86,
		DataFormat_B8G8R8A8_UNORM = 87,
		DataFormat_B8G8R8X8_UNORM = 88,
		DataFormat_R10G10B10_XR_BIAS_A2_UNORM = 89,
		DataFormat_B8G8R8A8_TYPELESS = 90,
		DataFormat_B8G8R8A8_UNORM_SRGB = 91,
		DataFormat_B8G8R8X8_TYPELESS = 92,
		DataFormat_B8G8R8X8_UNORM_SRGB = 93,
		DataFormat_BC6H_TYPELESS = 94,
		DataFormat_BC6H_UF16 = 95,
		DataFormat_BC6H_SF16 = 96,
		DataFormat_BC7_TYPELESS = 97,
		DataFormat_BC7_UNORM = 98,
		DataFormat_BC7_UNORM_SRGB = 99,
		DataFormat_AYUV = 100,
		DataFormat_Y410 = 101,
		DataFormat_Y416 = 102,
		DataFormat_NV12 = 103,
		DataFormat_P010 = 104,
		DataFormat_P016 = 105,
		DataFormat_420_OPAQUE = 106,
		DataFormat_YUY2 = 107,
		DataFormat_Y210 = 108,
		DataFormat_Y216 = 109,
		DataFormat_NV11 = 110,
		DataFormat_AI44 = 111,
		DataFormat_IA44 = 112,
		DataFormat_P8 = 113,
		DataFormat_A8P8 = 114,
		DataFormat_B4G4R4A4_UNORM = 115,

		DataFormat_P208 = 130,
		DataFormat_V208 = 131,
		DataFormat_V408 = 132,

		DataFormat_SAMPLER_FEEDBACK_MIN_MIP_OPAQUE = 189,
		DataFormat_SAMPLER_FEEDBACK_MIP_REGION_USED_OPAQUE = 190,

		DataFormat_DEFAULT_BACKBUFFER = DataFormat_R8G8B8A8_UNORM,
		DataFormat_DEFAULT_DEPTHSTENCIL = DataFormat_D32_FLOAT,
		DataFormat_FORCE_UINT = 0xffffffff
	};

	struct FrameBufferTextureSpec
	{
		FrameBufferTextureSpec() = default;
		FrameBufferTextureSpec(FrameBufferTextureFormat format) : textureFormat(format) {}

		FrameBufferTextureFormat textureFormat = FrameBufferTextureFormat::DataFormat_UNKNOWN;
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