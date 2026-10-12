#pragma once
#include "Defenestrate/common.h"
#include "Defenestrate/types.h"

namespace Defenestrate
{
	enum class ShaderElement
	{
		NONE,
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

	struct InputLayoutDescription
	{
		void AddRootConstant(uint32_t&& num32bitVals, uint32_t&& register_, uint32_t&& space = 0u);
		void AddCBV(uint32_t&& register_, uint32_t&& space = 0u);
		void AddSRV(uint32_t&& register_, uint32_t&& space = 0u);
		void AddUAV(uint32_t&& register_, uint32_t&& space = 0u);
		//void AddSampler();

		std::vector<ResourceDesc> inputs;
	};

	struct PipelineDescription
	{

	};
}