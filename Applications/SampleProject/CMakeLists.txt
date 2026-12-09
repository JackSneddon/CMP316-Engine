set(APP_NAME "SampleProject")


add_executable(${APP_NAME})


target_sources(${APP_NAME} PRIVATE
"Configuration.cpp"
Game.cpp
 "Game.h"
"../../Resources/Shaders/RendererCommon.h")

add_subdirectory(Behaviours)
add_subdirectory(PureSystems)



# -=-=-=-=-=-=-=-=-=-=-=- LINK ENGINE AND OTHER LIBRARIES -=-=-=-=-=-=-=-=-=-=-=-
target_link_libraries(${APP_NAME} PRIVATE Engine)


 
# -=-=-=-=-=-=-=-=-=-=-=- COPY RESOURCES FOR SHARD BUILDING -=-=-=-=-=-=-=-=-=-=-=-
add_custom_target(CopyResources ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/Resources
            $<TARGET_FILE_DIR:${APP_NAME}>/Resources
    VERBATIM)
add_custom_command(TARGET ${APP_NAME} POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/Resources/ $<TARGET_FILE_DIR:${APP_NAME}>/Resources/)



# -=-=-=-=-=-=-=-=-=-=-=- DEBUG / RELEASE & MACROS & STANDRD -=-=-=-=-=-=-=-=-=-=-=-
target_compile_definitions(${APP_NAME} PRIVATE $<$<CONFIG:Debug>:DEBUG>)
target_compile_definitions(${APP_NAME} PRIVATE $<$<CONFIG:Release>:RELEASE>)

if ((MSVC) AND (MSVC_VERSION GREATER_EQUAL 1914))
    target_compile_options(${APP_NAME} INTERFACE "/Zc:__cplusplus")
endif()

set_property(TARGET ${APP_NAME} PROPERTY CXX_STANDARD 23)



# -=-=-=-=-=-=-=-=-=-=-=- MOVE DEPENDENCIES INTO WORKING DIRECTORY -=-=-=-=-=-=-=-=-=-=-=-

if(WIN32)
	add_custom_target(StageRuntime
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:SDL3::SDL3>
            "${DXC_COMPILER_DLL}"
            "${DXC_DXIL_DLL}"
            $<TARGET_FILE:imgui>
            $<TARGET_FILE:Preprocessor>
            $<TARGET_FILE_DIR:${APP_NAME}>
        VERBATIM)
    add_dependencies(${APP_NAME} StageRuntime)

    add_custom_target(StageAgility
    COMMAND ${CMAKE_COMMAND} -E make_directory $<TARGET_FILE_DIR:${APP_NAME}>/D3D12
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${AGILITY_CORE}" $<TARGET_FILE_DIR:${APP_NAME}>/D3D12
    VERBATIM)
    if(AGILITY_LAYERS)
        add_custom_command(TARGET StageAgility POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${AGILITY_LAYERS}" $<TARGET_FILE_DIR:${APP_NAME}>/D3D12
            VERBATIM)
    endif()
    add_dependencies(${APP_NAME} StageAgility)
endif()