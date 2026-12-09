#pragma once
#include "Transform.h"
#include <Defenestrate/Defenestrate.h>

class Camera : public Defenestrate::BehaviorBase
{
public:
	Camera() = default;
	virtual ~Camera() = default;
	DEFAULT_COPY_MOVE(Camera)

public:
	void OnLoad() override
	{
		transform = DFS_SCENE->GetBehaviour<Transform>(entity);
		auto platform = Defenestrate::Core::serviceLocator.Get< Defenestrate::Platform>();

		float viewWidth = 50.f * platform->GetDesktopAspectRatio();
		float viewHeight = 50.f;
		frameData.projection = glm::orthoLH_ZO(-viewWidth * 0.5f, viewWidth * 0.5f, -viewHeight * 0.5f, viewHeight * 0.5f, 1000.f, 0.01f);
		frameData.view = glm::lookAtLH(glm::vec3(0, 0, -10), glm::vec3(0, 0, 0), glm::vec3(0, 1, 0));
	}
public:
	FrameData frameData;

private:
	Behaviour<Transform> transform;
};