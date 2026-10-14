cmake_minimum_required(VERSION 3.25)

project(Defenestrate)

include(FetchContent)
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

# SDL3
# We want to build SDL3 as a shared library (DLL), and we don't need
# the static library, tests, or examples.

set(SDL_SHARED ON CACHE BOOL "Build shared SDL3" FORCE)
set(SDL_STATIC OFF CACHE BOOL "Do not build static SDL3" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "Do not build SDL3 test support" FORCE)
set(SDL_TESTS OFF CACHE BOOL "Do not build SDL3 tests" FORCE)
set(SDL_EXAMPLES OFF CACHE BOOL "Do not build SDL3 examples" FORCE)
set(SDL3IMAGE_INSTALL OFF)
set(BUILD_SHARED_LIBS OFF)
set(SDL3IMAGE_AVIF OFF CACHE BOOL "" FORCE)
set(SDL3IMAGE_JXL OFF CACHE BOOL "" FORCE)
set(SDL3IMAGE_TIF OFF CACHE BOOL "" FORCE)
set(SDL3IMAGE_WEBP OFF CACHE BOOL "" FORCE)
set(SDL3IMAGE_SAMPLES OFF CACHE BOOL "" FORCE)
set(SDL3IMAGE_TESTS OFF CACHE BOOL "" FORCE)

# FetchContent will download SDL3 from the specified Git repository
# and tag, and make it available for linking in our project.
# Give it a meaningful name, tell us where to find it and which
# version, and don’t get the full commit history

FetchContent_Declare( SDL3 GIT_REPOSITORY https://github.com/libsdl-org/SDL.git GIT_TAG release-3.4.16 GIT_SHALLOW TRUE )
FetchContent_MakeAvailable(SDL3)
FetchContent_Declare(SDL3_image GIT_REPOSITORY https://github.com/libsdl-org/SDL_image.git GIT_TAG release-3.4.8 GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(SDL3_image)

FetchContent_Declare(
	glm
	GIT_REPOSITORY	https://github.com/g-truc/glm.git
	GIT_TAG 	0af55ccecd98d4e5a8d1fad7de25ba429d60e863 #refs/tags/1.0.1
)

FetchContent_MakeAvailable(glm)

add_subdirectory(Defenestrate)
target_link_libraries(Engine PRIVATE SDL3::SDL3)
target_link_libraries(Engine PRIVATE SDL3_image::SDL3_image)
target_link_libraries(Engine PUBLIC glm::glm)
target_link_libraries(Engine PRIVATE d3d12.lib)
target_link_libraries(Engine PRIVATE dxgi)
target_link_libraries(Engine PRIVATE d3dcompiler.lib)

add_subdirectory(Application)
target_link_libraries(Application PRIVATE Engine)
#target_link_libraries(Application PRIVATE glm::glm)

# For Release/Debug macros
target_compile_definitions(Engine PRIVATE $<$<CONFIG:Debug>:DEBUG>)
target_compile_definitions(Engine PRIVATE $<$<CONFIG:Release>:RELEASE>)

set_property(TARGET Engine PROPERTY CXX_STANDARD 23)
set_property(TARGET Application PROPERTY CXX_STANDARD 23)

if ((MSVC) AND (MSVC_VERSION GREATER_EQUAL 1914))
    target_compile_options(Engine INTERFACE "/Zc:__cplusplus")
    target_compile_options(Application INTERFACE "/Zc:__cplusplus")
endif()
if(WIN32)
	add_custom_target(StageRuntime
		COMMAND ${CMAKE_COMMAND} -E copy_if_different
			$<TARGET_FILE:SDL3::SDL3> $<TARGET_FILE_DIR:Application>
		VERBATIM)
	add_dependencies(Application StageRuntime)
	add_custom_target(StageRuntime
		COMMAND ${CMAKE_COMMAND} -E copy_if_different
			$<TARGET_FILE:SDL3_image::SDL3_image> $<TARGET_FILE_DIR:Application>
		VERBATIM)
	add_dependencies(Application StageRuntime)
endif()