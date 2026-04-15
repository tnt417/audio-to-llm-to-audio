#pragma once

#include <string>
#include <functional>
#include "llama.h"
#include "vector"

struct PrompterConfig {
    std::string model_path;
    int32_t n_ctx = 2048;
    int32_t n_gpu_layers = 99;
    float temp = 0.8f;
    float top_p = 0.95f;
    float min_p = 0.1f;
    bool use_mmap = false;
};

class LlmPrompter {
public:
    explicit LlmPrompter(const PrompterConfig& config);
    ~LlmPrompter();

    // Streaming interface: callback is called for every new token/piece
    void generate(const std::string& prompt,
                  std::function<void(const std::string&)> token_callback);

    // Clears the KV cache for a fresh conversation
    void reset_context();

private:
    PrompterConfig config;
    llama_model* model = nullptr;
    llama_context* ctx = nullptr;
    const llama_vocab* vocab = nullptr;
    llama_token id_eot = -1;
    std::string system_message;

public:
    void set_system_message(const std::string &m) { system_message = m; }

private:
    int32_t n_past = 0; // Tracks position in KV cache

    void init_samplers();
    struct llama_sampler* sampler_chain = nullptr;

    llama_batch batch;
    void prepare_batch(const std::vector<llama_token>& tokens, int32_t start_pos);
};