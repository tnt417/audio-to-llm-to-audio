#include "llm_prompter.hpp"
#include "vector"
#include <iostream>

#include "llm_util.hpp"

LlmPrompter::LlmPrompter(const PrompterConfig &cfg) : config(cfg) {
    llama_log_set(llama_log_callback, nullptr);

    llama_backend_init();

    auto mparams = llama_model_default_params();
    mparams.n_gpu_layers = config.n_gpu_layers;
    mparams.use_mmap = config.use_mmap;

    model = llama_model_load_from_file(config.model_path.c_str(), mparams);
    if (!model) throw std::runtime_error("Failed to load model");

    auto cparams = llama_context_default_params();
    cparams.n_ctx = config.n_ctx;
    ctx = llama_init_from_model(model, cparams);
    vocab = llama_model_get_vocab(model);

    batch = llama_batch_init(config.n_ctx, 0, 1);

    std::vector<llama_token> temp_tokens(10);
    int n = llama_tokenize(vocab, "<turn|>", 7, temp_tokens.data(), temp_tokens.size(), false, true);

    if (n > 0) {
        id_eot = temp_tokens[0];
    }

    init_samplers();
}

void LlmPrompter::init_samplers() {
    sampler_chain = llama_sampler_chain_init(llama_sampler_chain_default_params());
    llama_sampler_chain_add(sampler_chain, llama_sampler_init_penalties(64, 1.15f, 0.1f, 0.1f));
    llama_sampler_chain_add(sampler_chain,
                            llama_sampler_init_dry(vocab, llama_model_n_ctx_train(model), 0.8f, 1.75f, 3, 64, nullptr,
                                                   0));
    llama_sampler_chain_add(sampler_chain, llama_sampler_init_temp(config.temp));
    llama_sampler_chain_add(sampler_chain, llama_sampler_init_top_p(config.top_p, 1));
    llama_sampler_chain_add(sampler_chain, llama_sampler_init_min_p(config.min_p, 1));
    llama_sampler_chain_add(sampler_chain, llama_sampler_init_dist(time(NULL)));
}

void LlmPrompter::generate(const std::string &prompt, std::function<void(const std::string &)> callback) {
    std::string full_prompt = "";

    if (n_past == 0 && !system_message.empty()) {
        full_prompt += "<|turn>system\n" + system_message + "<turn|>\n";
    }

    full_prompt += prompt;

    // 1. Tokenize (Ensure we add the BOS token if it's a new conversation)
    std::vector<llama_token> tokens(full_prompt.size() + 8);
    int n_tokens = llama_tokenize(vocab, full_prompt.c_str(), full_prompt.size(), tokens.data(), tokens.size(), n_past == 0,
                                  true);
    if (n_tokens <= 0) return;
    tokens.resize(n_tokens);

    batch.n_tokens = n_tokens;

    for (int i = 0; i < n_tokens; i++) {
        batch.token[i] = tokens[i];
        batch.pos[i] = n_past + i;
        batch.n_seq_id[i] = 1;
        batch.seq_id[i][0] = 0;
        // We only need logits for the very last token to start generating
        batch.logits[i] = (i == n_tokens - 1);
    }

    if (llama_decode(ctx, batch) != 0) return;
    n_past += n_tokens;

    // 3. Generation Loop (One token at a time)
    while (n_past < config.n_ctx) {
        llama_token curr_token = llama_sampler_sample(sampler_chain, ctx, -1);

        if (llama_vocab_is_eog(vocab, curr_token) || curr_token == id_eot) break;

        char buf[256];
        int n_chars = llama_token_to_piece(vocab, curr_token, buf, sizeof(buf), 0, true);
        if (n_chars > 0) callback(std::string(buf, n_chars));
        std::string s_buf(buf);

        batch.n_tokens = 1;
        batch.token[0] = curr_token;
        batch.pos[0] = n_past;
        batch.logits[0] = true;

        if (llama_decode(ctx, batch) != 0) break;

        n_past++;
    }
}

void LlmPrompter::reset_context() {
    llama_memory_t mem = llama_get_memory(ctx);

    llama_memory_seq_rm(mem, -1, -1, -1);

    n_past = 0;
}

LlmPrompter::~LlmPrompter() {
    llama_batch_free(batch);
    if (sampler_chain) llama_sampler_free(sampler_chain);
    if (ctx) llama_free(ctx);
    if (model) llama_model_free(model);
    llama_backend_free();
}
