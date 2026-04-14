//
// Created by ar560 on 4/14/26.
//

#include "main.h"
#include <iostream>
#include <vector>
#include "llm_prompter.hpp"

int main() {
    PrompterConfig config;
    config.model_path = "./gemma-4-E4B-it-Q4_0.gguf";

    try {
        LlmPrompter prompter(config);
        std::string prompt;

        while (true) {
            std::cout << "\n\nUser: ";

            if (!std::getline(std::cin, prompt) || prompt == "exit") break;

            std::string formatted_prompt =
                "<|turn>user\n" + prompt + "<turn|>\n" +
                "<|turn>model\n";

            std::cout << "Assistant: ";
            prompter.generate(formatted_prompt, [](const std::string& token) {
                std::cout << token << std::flush;
            });
        }
    } catch (const std::exception& e) {
        std::cerr << "Fatal Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}