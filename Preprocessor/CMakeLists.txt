add_library(Preprocessor SHARED)
set_target_properties(Preprocessor PROPERTIES LINKER_LANGUAGE CXX)
set_target_properties(Preprocessor PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON)

target_sources(Preprocessor PRIVATE
 "FSPacker.cpp"
 "FSPacker.hpp"
 "lz4.h" "lz4.c" "ShaderCompiler.cpp")

