add_executable(Application)
target_sources(Application PRIVATE
"Configuration.cpp"
Game.cpp
 "Game.h"
"../Shaders/RendererCommon.h")

 
# Copy shaders
file(REMOVE_RECURSE $<TARGET_FILE_DIR:Application>/Shaders)
add_custom_command(TARGET Application POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/Shaders $<TARGET_FILE_DIR:Application>/Shaders)