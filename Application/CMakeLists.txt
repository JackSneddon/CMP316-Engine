add_executable(Application)
target_sources(Application PRIVATE
"Configuration.cpp"
Game.cpp
 "Game.h"
"../Resources/Shaders/RendererCommon.h")

add_subdirectory(Behaviours)
add_subdirectory(PureSystems)
 
# Copy shaders
add_custom_target(CopyResources ALL
#    COMMAND ${CMAKE_COMMAND} -E rm -rf $<TARGET_FILE_DIR:Application>/Resources
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/Resources
            $<TARGET_FILE_DIR:Application>/Resources
    VERBATIM)
add_custom_command(TARGET Application POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/Resources/ $<TARGET_FILE_DIR:Application>/Resources/)