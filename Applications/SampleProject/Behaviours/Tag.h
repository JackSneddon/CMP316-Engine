#pragma once
#include <Defenestrate/Defenestrate.h>
#include <Defenestrate/DefenestrateBehaviours.h>


class Tag : public Defenestrate::BehaviorBase
{
public:
	Tag() = default;
	virtual ~Tag() = default;
	DEFAULT_COPY_MOVE(Tag);

public:
	enum tags
	{
		Player,
		Asteroid,
		Bullet
	};
public:
	tags tag;

public: // serialiation

	// This function is called when this behaviour is getting written to a scene file
	// Serialize your data here
	std::vector<std::byte> Serialize() override
	{
		std::vector<std::byte> data;
		Defenestrate::SceneSerializer::Insert(&tag, sizeof(tag), data);
		return data;
	}

	// This function is called when this behaviour is getting loaded from a scene file
	// DeSerialize your data here
	void DeSerialize(std::vector<std::byte>&& blob) override
	{
		std::istringstream data(std::string(reinterpret_cast<const char*>(blob.data()), blob.size()));
		Defenestrate::SceneSerializer::ReadFrom(&tag, sizeof(tag), data);
	}

};