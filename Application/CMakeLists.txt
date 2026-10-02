add_executable(Application)
target_sources(Application PRIVATE
"Configuration.cpp"
Game.cpp
 "Game.h")

target_link_libraries(Application PRIVATE Engine)