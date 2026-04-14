//
// Created by ar560 on 4/14/26.
//

#pragma once
#include <string>

#include "llama.h"

// Custom log callback to filter out "noise"
inline void llama_log_callback(enum ggml_log_level level, const char * text, void * user_data) {
    std::string message(text);

    // Filter out the CUDA graph warmup and other common non-critical messages
    if (message.find("cuda_graph_compute") != std::string::npos ||
        message.find("graph warmup") != std::string::npos) {
        return;
        }

    // Redirect remaining logs to stderr so they don't mix with your stdout text
    if (level == GGML_LOG_LEVEL_ERROR) {
        fprintf(stderr, "[LLAMA ERROR]: %s", text);
    } else {
        // Optional: Redirect info/warn logs to a file or just silence them
        // fprintf(stderr, "[LLAMA INFO]: %s", text);
    }
}