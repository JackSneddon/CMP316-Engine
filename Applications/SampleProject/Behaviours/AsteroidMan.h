#pragma once
#include <Defenestrate/Defenestrate.h>
#include <Defenestrate/DefenestrateBehaviours.h>
#include "Asteroid.h"

class AsteroidMan : public Defenestrate::BehaviorBase
{
public:
	AsteroidMan() = default;
	virtual ~AsteroidMan() = default;
	DEFAULT_COPY_MOVE(AsteroidMan);

public:
	virtual void OnTick(const float& dt)
	{

	}

	// This function is called when this behavior is open in the inspector window, let the user edit values here
	virtual void OnDrawEditor() override
	{
		if(Im)
	}



private:

public: // serialiation

	// This function is called when this behaviour is getting written to a scene file
	// Serialize your data here
	std::vector<std::byte> Serialize() override
	{
		std::vector<std::byte> data;
		//Defenestrate::SceneSerializer::Insert(message, 32, data);
		return data;
	}

	// This function is called when this behaviour is getting loaded from a scene file
	// DeSerialize your data here
	void DeSerialize(std::vector<std::byte>&& blob) override
	{
		std::istringstream data(std::string(reinterpret_cast<const char*>(blob.data()), blob.size()));
		//Defenestrate::SceneSerializer::ReadFrom(message, 32, data);
	}

};