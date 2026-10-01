cmake_minimum_required(VERSION 3.24)

project(Defenestrate)

include(FetchContent)

# SDL3
# We want to build SDL3 as a shared library (DLL), and we don't need
# the static library, tests, or examples.

#set(SDL_SHARED ON CACHE BOOL "Build shared SDL3" FORCE)
#set(SDL_STATIC OFF CACHE BOOL "Do not build static SDL3" FORCE)
#set(SDL_TEST_LIBRARY OFF CACHE BOOL "Do not build SDL3 test support" FORCE)
#set(SDL_TESTS OFF CACHE BOOL "Do not build SDL3 tests" FORCE)
#set(SDL_EXAMPLES OFF CACHE BOOL "Do not build SDL3 examples" FORCE)

# FetchContent will download SDL3 from the specified Git repository
# and tag, and make it available for linking in our project.
# Give it a meaningful name, tell us where to find it and which
# version, and don’t get the full commit history

#FetchContent_Declare( SDL3 GIT_REPOSITORY https://github.com/libsdl-org/SDL.git GIT_TAG release-3.4.16 GIT_SHALLOW TRUE )
#FetchContent_MakeAvailable(SDL3)

file(GLOB_RECURSE ENGINE_SOURCES CONFIGRE_DEPENDS ${CMAKE_SOURCE_DIR}/Defenestrate/*.cpp)
add_library(Engine STATIC ${ENGINE_SOURCES})
target_include_directories(Engine PUBLIC ${CMAKE_SOURCE_DIR}/Engine/)
#target_link_libraries(Engine PRIVATE SDL3::SDL3)

add_executable(Application ${CMAKE_SOURCE_DIR}/Application/Game.cpp)
#target_include_directories(Application PUBLIC Application/)
target_link_libraries(Application PRIVATE Engine)


#if(WIN32)
	#add_custom_target(StageRuntime
		#COMMAND ${CMAKE_COMMAND} -E copy_if_different
			#$<TARGET_FILE:SDL3::SDL3> $<TARGET_FILE_DIR:Application>
		#VERBATIM)
	#add_dependencies(Application StageRuntime)
#endif()