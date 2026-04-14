//
// Created by ar560 on 4/14/26.
//

#include "main.h"
#include "iostream"
#include "llama.h"

int main() {

    llama_backend_init();

    llama_model_params model_params = llama_model_default_params();

    std::cout << "llama.cpp backend initialized successfully!" << std::endl;

    llama_backend_free();

    return 0;
}