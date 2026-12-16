#pragma once
#include <Defenestrate/Defenestrate.h>
#include <Defenestrate/DefenestrateBehaviours.h>

class DummyBehaviour : public Defenestrate::BehaviorBase
{
public:
	DummyBehaviour() = default;
	virtual ~DummyBehaviour() = default;
	DEFAULT_COPY_MOVE(DummyBehaviour);

public: 
	// This function is called when the scene loads or this behaviour is added to an entity
	virtual void OnLoad() override
	{
		DFS_DEBUG("The dummy behaviour for entity %s | %i has loaded!", DFS_SCENE->GetName(entity).c_str(), entity);
		return;

		// you can tell the scene this behaviour requires it's entity to have certain other behaviours.
		auto [transform, window] = DFS_SCENE->Require<Transform, WindowRep>(entity);
		// to use a behaviour reference, use the () operator.
		transform().Translate({ 0,10,0 });
	}

	// This function is called when play starts
	virtual void OnStart() override
	{
		DFS_DEBUG("The dummy behaviour for entity %s | %i has started!", DFS_SCENE->GetName(entity).c_str(), entity);
	}

	// This function is called every frame, where dt is the time since the last frame
	virtual void OnTick(const float& dt)
	{
		
	}

	// This function is called when a window is moved
	// this is called from a seperate thread to the main one
	// when this function is called, the main loop is not executing
	virtual void OnWindowMoved()
	{

	}

	// This function is called every physics tick, where step is the fixed physics timestep
	virtual void OnPhysicsTick(const float& step)
	{

	}

	// This function is called every frame before the scene is rendered
	virtual void OnRender() override
	{
		
	}

	// This function is called every frame, put Dear ImGUI draw calls here
	virtual void OnDrawUI()
	{
		// create a new ui window
		ImGui::Begin("Dummy Behavior Window");
		// display some text in the window
		ImGui::Text(message);
		// end the window
		ImGui::End();
	}

	// This function is called when this behavior is open in the inspector window, let the user edit values here
	virtual void OnDrawEditor() override
	{
		// input field for the dummy message
		ImGui::InputText("Dummy Text", message, 32);
		// button that prints the message to console
		if (ImGui::Button("Print"))
		{
			DFS_DEBUG("%s", message);
		}
	}

	// This function is called when the scene exits play
	virtual void OnExit() override
	{
		DFS_DEBUG("The dummy behaviour for entity %s | %i has exited!", DFS_SCENE->GetName(entity).c_str(), entity);
	}

private:
	char message[32];

public: // serialiation

	// This function is called when this behaviour is getting written to a scene file
	// Serialize your data here
	std::vector<std::byte> Serialize() override
	{
		std::vector<std::byte> data;
		Defenestrate::SceneSerializer::Insert(message, 32, data);
		return data;
	}

	// This function is called when this behaviour is getting loaded from a scene file
	// DeSerialize your data here
	void DeSerialize(std::vector<std::byte>&& blob) override
	{
		std::istringstream data(std::string(reinterpret_cast<const char*>(blob.data()), blob.size()));
		Defenestrate::SceneSerializer::ReadFrom(message, 32, data);
	}

};