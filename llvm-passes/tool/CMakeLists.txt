add_executable(constfold
    Main.cpp
    ../lib/ConstFoldAnalysis.cpp
    ../lib/ConstFoldPass.cpp
    )

target_link_libraries(constfold 
    LLVMCore
    LLVMIRReader
    LLVMPasses
    LLVMSupport)
target_include_directories(constfold PRIVATE "../include")
