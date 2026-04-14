cmake_minimum_required(VERSION 4.2)
project(ai)

set(CMAKE_CXX_STANDARD 14)

include(FetchContent)

FetchContent_Declare(
        llama-cpp
        GIT_REPOSITORY https://github.com/ggml-org/llama.cpp
        GIT_TAG        master
)
FetchContent_MakeAvailable(llama-cpp)

include_directories(.)

add_executable(llm-audio
        src/main.h
        src/main.cpp
        src/llm_prompter.cpp
        src/llm_prompter.hpp
        src/llm_util.h)

target_link_libraries(llm-audio PRIVATE llama)
