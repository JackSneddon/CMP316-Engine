add_library(Engine STATIC)

target_include_directories(Engine PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/..)
target_link_libraries(Engine PRIVATE SDL3::SDL3)

target_sources(Engine PRIVATE
	main.h
	Defenestrate.h
	macros.h
 "types.h")

add_subdirectory(Core)
add_subdirectory(Application)
add_subdirectory(Platform)