#pragma once
#include <Defenestrate/Defenestrate.h>
#include "Transform.h"

class Rendered : public Defenestrate::BehaviorBase
{
public:
	Rendered() = default;
	virtual ~Rendered() = default;
	DEFAULT_COPY_MOVE(Rendered);

public: // scene functions
	virtual void OnRender() override
	{
		instance.transform = transform().Matrix();
	}

public:
	void SetColour(const float4& c) { instance.colour = c; }
	float4 GetColour() const { return instance.colour; }

	void SetTexture(const uint& i) { instance.textureID = i; }
	uint GetTextureID() const { return instance.textureID; }

	const InstanceData& GetData() const { return instance; }
private:
	InstanceData instance;
	Behaviour<Transform> transform;
};