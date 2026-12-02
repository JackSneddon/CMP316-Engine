#pragma once
#define GLM_ENABLE_EXPERIMENTAL
#define GLM_FORCE_SSE2
#include <glm/ext.hpp>

typedef glm::vec2 float2;
typedef glm::vec3 float3;
typedef glm::vec4 float4;
typedef glm::ivec2 int2;
typedef glm::ivec3 int3;
typedef glm::ivec4 int4;
typedef glm::uvec2 uint2;
typedef glm::uvec3 uint3;
typedef glm::uvec4 uint4;
typedef glm::vec4 vector;
typedef glm::mat4 mat4;
typedef glm::mat4 matrix;

typedef unsigned int uint;


namespace Defenestrate
{
	struct EngineConfig
	{
		/// <summary>
		/// True if the game is running in editor mode.
		/// </summary>
		bool isEditor;

		/// <summary>
		/// Fixed time step used by the physics simulation.
		/// Given in seconds/step E.g. for 60 steps per second give 1/60.
		/// </summary>
		double physicsTimestep;

		/// <summary>
		/// Number of substeps the physics system should do per physics step
		/// </summary>
		uint physicsSubSteps;

		/// <summary>
		/// Direction gravity should act in
		/// </summary>
		float2 physicsGravityDir;

		/// <summary>
		/// Whether or not to display the window that GUI is tied to. 
		/// Does not hide GUI.
		/// </summary>
		bool showGUIWindow;

		/// <summary>
		/// As a percent of desktop height, how large should the GUI window be.
		/// </summary>
		float guiDesktopCoverPercent;

		/// <summary>
		/// The W:H ratio of the size of the GUI window.
		/// </summary>
		float guiWindowAspect;

		/// <summary>
		/// path to the SHARD file that resources are stored in.
		/// SHARD - Simple Here And Ready Data
		/// </summary>
		std::string SHARDFile;
	};
}