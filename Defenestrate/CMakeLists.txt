add_library(Engine STATIC)

target_include_directories(Engine PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/..)

target_sources(Engine PRIVATE
	main.h
	Defenestrate.h
	macros.h
	types.h
 "common.h"
"../Resources/Shaders/RendererCommon.h" "DefenestrateBehaviours.h")

add_subdirectory(Core)
add_subdirectory(Subsystems)
add_subdirectory(Application)
add_subdirectory(Platform)
add_subdirectory(Memory)
add_subdirectory(CoreBehaviours)