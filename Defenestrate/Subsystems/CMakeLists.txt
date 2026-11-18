target_sources(Engine PRIVATE
)

add_subdirectory(EntityManagement)
add_subdirectory(GUI)
add_subdirectory(Implementations) 
add_subdirectory("Input")
add_subdirectory(Renderer)
add_subdirectory(ResourceManager)
add_subdirectory(Physics)