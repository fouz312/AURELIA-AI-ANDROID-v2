cmake_minimum_required(VERSION 3.22.1)
project(aurelia_native LANGUAGES C CXX)

# Build the real llama.cpp runtime from source for the selected Android ABI.
include(FetchContent)
set(LLAMA_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(LLAMA_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(LLAMA_BUILD_SERVER OFF CACHE BOOL "" FORCE)
set(GGML_NATIVE OFF CACHE BOOL "" FORCE)
set(GGML_OPENMP OFF CACHE BOOL "" FORCE)
set(GGML_LLAMAFILE OFF CACHE BOOL "" FORCE)
set(LLAMA_CURL OFF CACHE BOOL "" FORCE)
set(LLAMA_OPENSSL OFF CACHE BOOL "" FORCE)
FetchContent_Declare(llama_cpp GIT_REPOSITORY https://github.com/ggml-org/llama.cpp.git GIT_TAG master GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(llama_cpp)

add_library(aurelia_native SHARED native-lib.cpp)
target_compile_features(aurelia_native PRIVATE cxx_std_17)
target_link_libraries(aurelia_native PRIVATE llama android log)
