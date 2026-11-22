#pragma once
#include "Transform.h"
#include <Defenestrate/Defenestrate.h>

class PhysicsBody : public Defenestrate::BehaviorBase
{
public:
	PhysicsBody() = default;
	virtual ~PhysicsBody() = default;
	DEFAULT_COPY_MOVE(PhysicsBody)

public:
	void OnLoad() override
	{
		transform = scene->GetBehaviour<Transform>(entity);
		phys = Defenestrate::Core::serviceLocator.Get<Defenestrate::PhysicsSystem>();

		
	}

	void OnDrawEditor() override
	{
		
	}
public:
	

private:
	Behaviour<Transform> transform;
	std::shared_ptr<Defenestrate::PhysicsSystem> phys;


public:
	std::vector<std::byte> Serialize() override
	{
		std::vector<std::byte> data;
		
		return data;
	}

	void DeSerialize(std::vector<std::byte>&& blob) override
	{
		std::istringstream data(std::string(reinterpret_cast<const char*>(blob.data()), blob.size()));
		
	}
};