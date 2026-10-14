#pragma once
#include "Defenestrate/common.h"
#include "Defenestrate/types.h"
#include "Defenestrate/macros.h"

namespace Defenestrate
{
	// -=-=-=-=-=-=-=-= SHADER INPUT LAYOUT -=-=-=-=-=-=-=-= 
	enum class ShaderElement
	{
		RootConstant,
		ConstantBuffer,
		ShaderResource,
		UnorderedAccess,
		Sampler
	};

	struct ResourceDesc
	{
		ShaderElement elementType;

		uint32_t register_;
		uint32_t space;
		uint32_t num32bitVals;
	};

	enum class TextureAddressMode
	{
		WRAP = 1,
		MIRROR = 2,
		CLAMP = 3,
		BORDER = 4,
		MIRROR_ONE = 5
	};

	struct SamplerDesc
	{
		uint32_t register_;
		TextureAddressMode addressMode;
		bool smoothSample = false;
	};

	struct InputLayoutDescription
	{
		void AddRootConstant(uint32_t&& num32bitVals, uint32_t&& register_, uint32_t&& space = 0u);
		void AddCBV(uint32_t&& register_, uint32_t&& space = 0u);
		void AddSRV(uint32_t&& register_, uint32_t&& space = 0u);
		void AddUAV(uint32_t&& register_, uint32_t&& space = 0u);
		void AddStaticSampler(uint32_t&& register_, bool&& smoothSample, TextureAddressMode&& addressMode);

		std::vector<ResourceDesc> inputs;
		std::vector<SamplerDesc> samplers;
	};

	class ShaderInputLayout
	{
		using ShaderInputLayoutRef = std::shared_ptr<ShaderInputLayout>;
	public:
		virtual ~ShaderInputLayout() = default;

		static ShaderInputLayoutRef MakeInputLayout(InputLayoutDescription& layout);
	};
	using ShaderInputLayoutRef = std::shared_ptr<ShaderInputLayout>;


	// -=-=-=-=-=-=-=-= PIPELINE STATE DESCRIPTION -=-=-=-=-=-=-=-= 

	enum class Cull
	{
		NONE = 1,
		FRONT = 2,
		BACK = 3,
	};

	enum class Operation
	{
		ADD = 1,
		SUBTRACT = 2,
		REV_SUBTRACT = 3,
		MIN = 4,
		MAX = 5
	};

	enum class LogicOperation
	{
		CLEAR = 0,
		SET = (CLEAR + 1),
		COPY = (SET + 1),
		COPY_INVERTED = (COPY + 1),
		NOOP = (COPY_INVERTED + 1),
		INVERT = (NOOP + 1),
		AND = (INVERT + 1),
		NAND = (AND + 1),
		OR = (NAND + 1),
		NOR = (OR + 1),
		XOR = (NOR + 1),
		EQUIV = (XOR + 1),
		AND_REVERSE = (EQUIV + 1),
		AND_INVERTED = (AND_REVERSE + 1),
		OR_REVERSE = (AND_INVERTED + 1),
		OR_INVERTED = (OR_REVERSE + 1)
	};

	enum class Blend
	{
		ZERO = 1,
		ONE = 2,
		SRC_COLOR = 3,
		INV_SRC_COLOR = 4,
		SRC_ALPHA = 5,
		INV_SRC_ALPHA = 6,
		DEST_ALPHA = 7,
		INV_DEST_ALPHA = 8,
		DEST_COLOR = 9,
		INV_DEST_COLOR = 10,
		SRC_ALPHA_SAT = 11,
		BLEND_FACTOR = 14,
		INV_BLEND_FACTOR = 15,
		SRC1_COLOR = 16,
		INV_SRC1_COLOR = 17,
		SRC1_ALPHA = 18,
		INV_SRC1_ALPHA = 19,
		ALPHA_FACTOR = 20,
		INV_ALPHA_FACTOR = 21
	};

	enum class DataFormat
	{
		UNKNOWN = 0,
		R32G32B32A32_TYPELESS = 1,
		R32G32B32A32_FLOAT = 2,
		R32G32B32A32_UINT = 3,
		R32G32B32A32_SINT = 4,
		R32G32B32_TYPELESS = 5,
		R32G32B32_FLOAT = 6,
		R32G32B32_UINT = 7,
		R32G32B32_SINT = 8,
		R16G16B16A16_TYPELESS = 9,
		R16G16B16A16_FLOAT = 10,
		R16G16B16A16_UNORM = 11,
		R16G16B16A16_UINT = 12,
		R16G16B16A16_SNORM = 13,
		R16G16B16A16_SINT = 14,
		R32G32_TYPELESS = 15,
		R32G32_FLOAT = 16,
		R32G32_UINT = 17,
		R32G32_SINT = 18,
		R32G8X24_TYPELESS = 19,
		D32_FLOAT_S8X24_UINT = 20,
		R32_FLOAT_X8X24_TYPELESS = 21,
		X32_TYPELESS_G8X24_UINT = 22,
		R10G10B10A2_TYPELESS = 23,
		R10G10B10A2_UNORM = 24,
		R10G10B10A2_UINT = 25,
		R11G11B10_FLOAT = 26,
		R8G8B8A8_TYPELESS = 27,
		R8G8B8A8_UNORM = 28,
		R8G8B8A8_UNORM_SRGB = 29,
		R8G8B8A8_UINT = 30,
		R8G8B8A8_SNORM = 31,
		R8G8B8A8_SINT = 32,
		R16G16_TYPELESS = 33,
		R16G16_FLOAT = 34,
		R16G16_UNORM = 35,
		R16G16_UINT = 36,
		R16G16_SNORM = 37,
		R16G16_SINT = 38,
		R32_TYPELESS = 39,
		D32_FLOAT = 40,
		R32_FLOAT = 41,
		R32_UINT = 42,
		R32_SINT = 43,
		R24G8_TYPELESS = 44,
		D24_UNORM_S8_UINT = 45,
		R24_UNORM_X8_TYPELESS = 46,
		X24_TYPELESS_G8_UINT = 47,
		R8G8_TYPELESS = 48,
		R8G8_UNORM = 49,
		R8G8_UINT = 50,
		R8G8_SNORM = 51,
		R8G8_SINT = 52,
		R16_TYPELESS = 53,
		R16_FLOAT = 54,
		D16_UNORM = 55,
		R16_UNORM = 56,
		R16_UINT = 57,
		R16_SNORM = 58,
		R16_SINT = 59,
		R8_TYPELESS = 60,
		R8_UNORM = 61,
		R8_UINT = 62,
		R8_SNORM = 63,
		R8_SINT = 64,
		A8_UNORM = 65,
		R1_UNORM = 66,
		R9G9B9E5_SHAREDEXP = 67,
		R8G8_B8G8_UNORM = 68,
		G8R8_G8B8_UNORM = 69,
		BC1_TYPELESS = 70,
		BC1_UNORM = 71,
		BC1_UNORM_SRGB = 72,
		BC2_TYPELESS = 73,
		BC2_UNORM = 74,
		BC2_UNORM_SRGB = 75,
		BC3_TYPELESS = 76,
		BC3_UNORM = 77,
		BC3_UNORM_SRGB = 78,
		BC4_TYPELESS = 79,
		BC4_UNORM = 80,
		BC4_SNORM = 81,
		BC5_TYPELESS = 82,
		BC5_UNORM = 83,
		BC5_SNORM = 84,
		B5G6R5_UNORM = 85,
		B5G5R5A1_UNORM = 86,
		B8G8R8A8_UNORM = 87,
		B8G8R8X8_UNORM = 88,
		R10G10B10_XR_BIAS_A2_UNORM = 89,
		B8G8R8A8_TYPELESS = 90,
		B8G8R8A8_UNORM_SRGB = 91,
		B8G8R8X8_TYPELESS = 92,
		B8G8R8X8_UNORM_SRGB = 93,
		BC6H_TYPELESS = 94,
		BC6H_UF16 = 95,
		BC6H_SF16 = 96,
		BC7_TYPELESS = 97,
		BC7_UNORM = 98,
		BC7_UNORM_SRGB = 99,
		AYUV = 100,
		Y410 = 101,
		Y416 = 102,
		NV12 = 103,
		P010 = 104,
		P016 = 105,
		_420_OPAQUE = 106,
		YUY2 = 107,
		Y210 = 108,
		Y216 = 109,
		NV11 = 110,
		AI44 = 111,
		IA44 = 112,
		P8 = 113,
		A8P8 = 114,
		B4G4R4A4_UNORM = 115,

		P208 = 130,
		V208 = 131,
		V408 = 132,

		SAMPLER_FEEDBACK_MIN_MIP_OPAQUE = 189,
		SAMPLER_FEEDBACK_MIP_REGION_USED_OPAQUE = 190,

		DEFAULT_BACKBUFFER = R8G8B8A8_UNORM,
		DEFAULT_DEPTHSTENCIL = D32_FLOAT,
		FORCE_UINT = 0xffffffff
	};

	struct RasterizerState
	{
		bool wireframe = false;
		Cull cullmode = Cull::BACK;

		bool frontCounterClockwise = true;

		int depthBias = 0;
		float depthBiasClamp = 0.f;
		bool depthClipEnabled = false;

		bool multisampleEnabled = false;
		bool antialiasedLineEnabled = false;

		uint32_t forcedSampleCount = 0;
		bool conservativeRaster = false; 
	};

	struct BlendDescription
	{
		bool aphaToCoverageEnabled = false;
		bool blendEnabled = false;
		bool logicOpEnabled = false;
		Blend sourceBlend = Blend::ONE;
		Blend destinationBlend = Blend::ZERO;
		Operation blendOperation = Operation::ADD;
		Blend sourceBlendAlpha = Blend::ONE;
		Blend destinationBlendAlpha = Blend::ZERO;
		Operation blendOperationAlpha = Operation::ADD;
		LogicOperation logicalOperation = LogicOperation::NOOP;
	};

	struct ShaderDescription
	{
		const wchar_t* fileName;
		const wchar_t* entrypoint;
	};

	struct PipelineDescription
	{
		// rasterization 
		RasterizerState rasterizer;

		// output merger 
		// I would put depth stencil config here, but this is a 2D engine so no configuring that
		BlendDescription blendDesc;
		DataFormat renderTargetsFormat = DataFormat::R8G8B8A8_UNORM;
		uint32_t sampleCount = 1;
		uint32_t sampleQuality = 0;

		// shaders
		ShaderDescription vertexShader; void SetVertexShader(const wchar_t* fileName, const wchar_t* entrypoint = L"main") { vertexShader.fileName = fileName; vertexShader.entrypoint = entrypoint; };
		ShaderDescription pixelShader; void SetPixelShader(const wchar_t* fileName, const wchar_t* entrypoint = L"main") { pixelShader.fileName = fileName; pixelShader.entrypoint = entrypoint; };
	};

	class PipelineState
	{
		using PipelineStateRef = std::shared_ptr<PipelineState>;
	public:
		virtual ~PipelineState() = default;

		virtual void Bind() = 0;
		virtual void UnBind() = 0;

		static PipelineStateRef MakePipeline(PipelineDescription& desc, ShaderInputLayoutRef inputLayout);
	};
	using PipelineStateRef = std::shared_ptr<PipelineState>;

}