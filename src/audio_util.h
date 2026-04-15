//
// Created by ar560 on 4/14/26.
//

#pragma once
#include "miniaudio.h"

#include <thread>
#include <vector>

void play_audio_from_file(std::string path) {
    ma_result result;
    ma_engine engine;

    result = ma_engine_init(NULL, &engine);

    if (result != MA_SUCCESS) {
        printf("Failed to initialize audio engine.");
        return;
    }

    ma_engine_play_sound(&engine, path.c_str(), NULL);

    getchar();

    ma_engine_uninit(&engine);
}

void play_audio(const std::vector<float>& samples, int sample_rate) {
    ma_result result;
    ma_engine engine;
    ma_device_config deviceConfig;
    ma_device device;

    // 1. Initialize the audio engine
    result = ma_engine_init(NULL, &engine);
    if (result != MA_SUCCESS) return;

    // 2. Configure the sound from your raw buffer
    ma_audio_buffer_config config = ma_audio_buffer_config_init(
        ma_format_f32,
        1,              // Mono (sherpa-onnx default)
        samples.size(),
        samples.data(),
        NULL
    );
    config.sampleRate = sample_rate;

    ma_audio_buffer buffer;
    ma_audio_buffer_init(&config, &buffer);

    // 3. Play it!
    ma_engine_play_sound(&engine, (const char*)&buffer, NULL);

    // Keep the thread alive until the sound finishes
    // (In a real app, you'd do this asynchronously)
    float duration = (float)samples.size() / sample_rate;
    std::this_thread::sleep_for(std::chrono::milliseconds((int)(duration * 1000)));

    ma_engine_uninit(&engine);
}