cmake_minimum_required(VERSION 4.2)
project(llm-audio)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Enable CUDA support
set(GGML_CUDA ON CACHE BOOL "Build with CUDA support" FORCE)

# Optimize for 3070 Ti (Ampere architecture)
# This prevents long compile times for unused architectures
set(CMAKE_CUDA_ARCHITECTURES 86 CACHE STRING "Target CUDA architecture" FORCE)
# Force Sherpa to build with CUDA support
set(SHERPA_ONNX_ENABLE_GPU ON CACHE BOOL "" FORCE)
set(SHERPA_ONNX_ENABLE_ONNXRUNTIME_GPU ON CACHE BOOL "" FORCE)

# Ensure it targets your 3070 Ti (Compute 8.6)
set(CMAKE_CUDA_ARCHITECTURES 86 CACHE STRING "" FORCE)

# If you are using ALSA/Pulse in WSL, ensure this is on for audio
set(SHERPA_ONNX_ENABLE_ALSA ON CACHE BOOL "" FORCE)
include(FetchContent)

FetchContent_Declare(
        llama-cpp
        GIT_REPOSITORY https://github.com/ggml-org/llama.cpp
        GIT_TAG        master
)

FetchContent_Declare(
        sherpa_onnx
        GIT_REPOSITORY https://github.com/k2-fsa/sherpa-onnx.git
        GIT_TAG        v1.12.33
)

FetchContent_Declare(
        miniaudio
        GIT_REPOSITORY https://github.com/mackron/miniaudio.git
        GIT_TAG master
)

FetchContent_MakeAvailable(llama-cpp sherpa_onnx miniaudio)

add_executable(llm-audio
        src/main.h
        src/main.cpp
        src/llm_prompter.cpp
        src/llm_prompter.hpp
        src/llm_util.hpp
        src/tts-test.hpp
        src/audio_util.h
        )

target_include_directories(llm-audio PRIVATE
        src/
        ${sherpa_onnx_SOURCE_DIR}
        ${sherpa_onnx_SOURCE_DIR}/sherpa-onnx/c-api
)

message(STATUS "Sherpa Source Dir: ${sherpa_onnx_SOURCE_DIR}")

target_link_libraries(llm-audio PRIVATE llama sherpa-onnx-cxx-api miniaudio)
