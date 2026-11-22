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
set(SDLIMAGE_INSTALL OFF)
set(BUILD_SHARED_LIBS OFF)
set(SDLIMAGE_AVIF OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_JXL OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_TIF OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_WEBP OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_SAMPLES OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_TESTS OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_TESTS OFF CACHE BOOL "" FORCE)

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

FetchContent_Declare(imgui GIT_REPOSITORY https://github.com/ocornut/imgui.git GIT_TAG docking GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(imgui)

FetchContent_Declare(box2d GIT_REPOSITORY https://github.com/erincatto/box2d.git GIT_TAG v3.2.0 GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(box2d)


if(WIN32)
    FetchContent_Declare(
        dxc
        URL           https://www.nuget.org/api/v2/package/Microsoft.Direct3D.DXC/1.8.2407.11
        DOWNLOAD_NAME dxc.zip          # force a .zip name so CMake extracts it
    )
    FetchContent_MakeAvailable(dxc)

    function(dxc_find OUTVAR NAME ARCH_FILTER)
        file(GLOB_RECURSE _all RELATIVE "${dxc_SOURCE_DIR}" "${dxc_SOURCE_DIR}/*")
        string(REPLACE "." "\\." _name_re "${NAME}")
        list(FILTER _all INCLUDE REGEX "(^|/)${_name_re}$")
        if(ARCH_FILTER)
            list(FILTER _all INCLUDE REGEX "(^|/)x64(/|$)")
        endif()
        list(LENGTH _all _count)
        if(_count GREATER 0)
            list(GET _all 0 _first)
            set(${OUTVAR} "${dxc_SOURCE_DIR}/${_first}" PARENT_SCOPE)
        else()
            set(${OUTVAR} "" PARENT_SCOPE)
        endif()
    endfunction()

    dxc_find(DXC_COMPILER_DLL dxcompiler.dll ON)
    dxc_find(DXC_DXIL_DLL     dxil.dll       ON)
    dxc_find(DXC_LIB          dxcompiler.lib ON)
    dxc_find(DXC_HEADER       dxcapi.h       OFF)
    get_filename_component(DXC_INCLUDE_DIR "${DXC_HEADER}" DIRECTORY)

    message(STATUS "DXC_COMPILER_DLL=${DXC_COMPILER_DLL}")
    message(STATUS "DXC_DXIL_DLL=${DXC_DXIL_DLL}")
    message(STATUS "DXC_LIB=${DXC_LIB}")
    message(STATUS "DXC_HEADER=${DXC_HEADER}")

    add_library(dxc_import SHARED IMPORTED)
    set_target_properties(dxc_import PROPERTIES
        IMPORTED_IMPLIB   "${DXC_LIB}"
        IMPORTED_LOCATION "${DXC_COMPILER_DLL}"
        INTERFACE_INCLUDE_DIRECTORIES "${DXC_INCLUDE_DIR}"
     )

    FetchContent_Declare(
        agility
        URL           https://www.nuget.org/api/v2/package/Microsoft.Direct3D.D3D12/1.619.6
        DOWNLOAD_NAME agility.zip
    )
    FetchContent_MakeAvailable(agility)

    file(GLOB_RECURSE _agility_all RELATIVE "${agility_SOURCE_DIR}" "${agility_SOURCE_DIR}/*")
    list(FILTER _agility_all INCLUDE REGEX "(^|/)x64(/|$)")
    set(AGILITY_CORE   "")
    set(AGILITY_LAYERS "")
    foreach(f ${_agility_all})
        if(f MATCHES "(^|/)D3D12Core\\.dll$")
            set(AGILITY_CORE   "${agility_SOURCE_DIR}/${f}")
        elseif(f MATCHES "(^|/)d3d12SDKLayers\\.dll$")
            set(AGILITY_LAYERS "${agility_SOURCE_DIR}/${f}")
        endif()
    endforeach()
    if(NOT AGILITY_CORE)
        message(FATAL_ERROR "Agility SDK: D3D12Core.dll (x64) not found in ${agility_SOURCE_DIR}")
    endif()

endif()

# -=-=-=-=-=-=-=-=-=-=-=- IMGUI -=-=-=-=-=-=-=-=-=-=-=-
add_library(imgui STATIC
${imgui_SOURCE_DIR}/imgui.cpp
${imgui_SOURCE_DIR}/imgui_draw.cpp
${imgui_SOURCE_DIR}/imgui_demo.cpp
${imgui_SOURCE_DIR}/imgui_widgets.cpp
${imgui_SOURCE_DIR}/imgui_tables.cpp
${imgui_SOURCE_DIR}/backends/imgui_impl_sdl3.cpp
${imgui_SOURCE_DIR}/backends/imgui_impl_sdlgpu3.cpp
)

target_include_directories(imgui PUBLIC
${imgui_SOURCE_DIR}
${imgui_SOURCE_DIR}/backends
)
target_link_libraries(imgui PUBLIC SDL3::SDL3)

# -=-=-=-=-=-=-=-=-=-=-=- PREPROCESSOR -=-=-=-=-=-=-=-=-=-=-=-
add_subdirectory(Preprocessor)

# for shader precomp
if(WIN32)
	target_link_libraries(Preprocessor PRIVATE d3d12.lib)
	target_link_libraries(Preprocessor PRIVATE dxgi)
	target_link_libraries(Preprocessor PRIVATE d3dcompiler.lib)
	#target_link_libraries(Engine PRIVATE dxcompiler.lib)
    target_link_libraries(Preprocessor PRIVATE dxc_import)

endif()
#-=-=-=-=-=-=-=-=-=-=-=- ENGINE -=-=-=-=-=-=-=-=-=-=-=-
add_subdirectory(Defenestrate)
target_link_libraries(Engine PRIVATE SDL3::SDL3)
target_link_libraries(Engine PRIVATE SDL3_image::SDL3_image)
target_link_libraries(Engine PUBLIC glm::glm)
target_link_libraries(Engine PUBLIC imgui)
target_link_libraries(Engine PUBLIC Preprocessor)
target_link_libraries(Engine PRIVATE box2d)

if(WIN32)
	target_link_libraries(Engine PRIVATE d3d12.lib)
	target_link_libraries(Engine PRIVATE dxgi)
	target_link_libraries(Engine PRIVATE d3dcompiler.lib)
	#target_link_libraries(Engine PRIVATE dxcompiler.lib)
    target_link_libraries(Engine PRIVATE dxc_import)

endif()


# -=-=-=-=-=-=-=-=-=-=-=- APPLICATION -=-=-=-=-=-=-=-=-=-=-=-
add_subdirectory(Application)
target_link_libraries(Application PRIVATE Engine)
#target_link_libraries(Application PRIVATE glm::glm)

# -=-=-=-=-=-=-=-=-=-=-=- DEBUG / RELEASE MACROS -=-=-=-=-=-=-=-=-=-=-=-
target_compile_definitions(Engine PRIVATE $<$<CONFIG:Debug>:DEBUG>)
target_compile_definitions(Engine PRIVATE $<$<CONFIG:Release>:RELEASE>)

# -=-=-=-=-=-=-=-=-=-=-=- C++ STANDARD -=-=-=-=-=-=-=-=-=-=-=-
set_property(TARGET Engine PROPERTY CXX_STANDARD 23)
set_property(TARGET Application PROPERTY CXX_STANDARD 23)
set_property(TARGET Preprocessor PROPERTY CXX_STANDARD 23)

# -=-=-=-=-=-=-=-=-=-=-=- POST-BUILD COMMANDS -=-=-=-=-=-=-=-=-=-=-=-

if ((MSVC) AND (MSVC_VERSION GREATER_EQUAL 1914))
    target_compile_options(Engine INTERFACE "/Zc:__cplusplus")
    target_compile_options(Application INTERFACE "/Zc:__cplusplus")
    target_compile_options(Preprocessor INTERFACE "/Zc:__cplusplus")
endif()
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