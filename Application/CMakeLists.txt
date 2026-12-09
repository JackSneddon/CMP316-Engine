add_executable(Application)
target_sources(Application PRIVATE
"Configuration.cpp"
Game.cpp
 "Game.h"
"../Resources/Shaders/RendererCommon.h")

add_subdirectory(Behaviours)
add_subdirectory(PureSystems)
 
# -=-=-=-=-=-=-=-=-=-=-=- COPY RESOURCES FOR SHARD BUILDING -=-=-=-=-=-=-=-=-=-=-=-
add_custom_target(CopyResources ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/Resources
            $<TARGET_FILE_DIR:Application>/Resources
    VERBATIM)
add_custom_command(TARGET Application POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/Resources/ $<TARGET_FILE_DIR:Application>/Resources/)

# -=-=-=-=-=-=-=-=-=-=-=- MOVE DEPENDENCIES INTO WORKING DIRECTORY -=-=-=-=-=-=-=-=-=-=-=-

if(WIN32)
	add_custom_target(StageRuntime
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:SDL3::SDL3>
            "${DXC_COMPILER_DLL}"
            "${DXC_DXIL_DLL}"
            $<TARGET_FILE:imgui>
            $<TARGET_FILE:Preprocessor>
            $<TARGET_FILE_DIR:Application>
        VERBATIM)
    add_dependencies(Application StageRuntime)

    add_custom_target(StageAgility
    COMMAND ${CMAKE_COMMAND} -E make_directory $<TARGET_FILE_DIR:Application>/D3D12
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${AGILITY_CORE}" $<TARGET_FILE_DIR:Application>/D3D12
    VERBATIM)
    if(AGILITY_LAYERS)
        add_custom_command(TARGET StageAgility POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${AGILITY_LAYERS}" $<TARGET_FILE_DIR:Application>/D3D12
            VERBATIM)
    endif()
    add_dependencies(Application StageAgility)
endif()