add_executable(Application)
target_sources(Application PRIVATE
Game.cpp
)

target_link_libraries(Application PRIVATE Engine)