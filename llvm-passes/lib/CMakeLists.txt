#===============================================================================
# See: https://llvm.org/docs/CMake.html#developing-llvm-passes-out-of-source
#===============================================================================
add_library(ConstFold MODULE
    ConstFoldAnalysis.cpp
    ConstFoldPass.cpp
    ConstFoldPlugin.cpp)

target_include_directories(ConstFold PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/../include")
