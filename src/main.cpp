//
// Created by ar560 on 4/14/26.
//

#include "main.h"
#include "tts-test.hpp"
#include <iostream>
#include <vector>
#include "llm_prompter.hpp"

int main() {

    // get_text();

    PrompterConfig config;
    config.model_path = "./gemma-4-E4B-it-Q4_0.gguf";

    try {
        LlmPrompter prompter(config);

        prompter.set_system_message(
            "You are a helpful assistant. Respond using plain text only. STRICT RULE: Do not use any emojis, emoticons, or decorative punctuation. Keep your messages friendly and helpful, but avoid any non-alphanumeric characters excluding period, exclamation, commas, and question marks.");

        std::string prompt;

        while (true) {
            std::string response;

            std::cout << "\n\nUser: ";

            if (!std::getline(std::cin, prompt) || prompt == "exit") break;

            std::string formatted_prompt =
                    "<|turn>user\n" + prompt + "<turn|>\n" +
                    "<|turn>model\n";

            std::cout << "Assistant: ";
            prompter.generate(formatted_prompt, [&response](const std::string &token) {
                response.append(token);
                std::cout << token << std::flush;
            });

            std::thread t(text_to_speech, response);

            t.detach();
        }
    } catch (const std::exception &e) {
        std::cerr << "Fatal Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
