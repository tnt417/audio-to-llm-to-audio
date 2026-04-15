//
// Created by ar560 on 4/14/26.
//

#pragma once

#include <cstdint>
#include <cstdio>
#include <string>

#include "audio_util.h"
#include "sherpa-onnx/c-api/cxx-api.h"

static int32_t ProgressCallback(const float *samples, int32_t num_samples,
                                float progress, void *arg) {
  printf("Progress: %.3f%%\n", progress * 100);
  // return 1 to continue generating
  // return 0 to stop generating
  return 1;
}

inline int text_to_speech(std::string text) {
  using namespace sherpa_onnx::cxx;  // NOLINT
  OfflineTtsConfig config;

  config.model.kokoro.model = "./kokoro-en-v0_19/model.onnx";
  config.model.kokoro.voices = "./kokoro-en-v0_19/voices.bin";
  config.model.kokoro.tokens = "./kokoro-en-v0_19/tokens.txt";
  config.model.kokoro.data_dir = "./kokoro-en-v0_19/espeak-ng-data";

  config.model.num_threads = 8;
  config.model.provider = "cuda";

  // If you don't want to see debug messages, please set it to 0
  config.model.debug = 0;

  std::string filename = "./generated-kokoro-en-cxx.wav";

  auto tts = OfflineTts::Create(config);
  int32_t sid = 0;
  float speed = 1.3;  // larger -> faster in speech speed
  GenerationConfig gen_config;
  gen_config.sid = sid;
  gen_config.speed = speed;
  gen_config.silence_scale = 0.2f;

#if 1
  // If you don't want to use a callback, then please enable this branch
  GeneratedAudio audio = tts.Generate(text, gen_config);
#else
  GeneratedAudio audio = tts.Generate(text, gen_config, ProgressCallback);
#endif

  WriteWave(filename, {audio.samples, audio.sample_rate});

    // play_audio(audio.samples, audio.sample_rate);
  play_audio_from_file(filename);

  // fprintf(stderr, "Input text is: %s\n", text.c_str());
  // fprintf(stderr, "Speaker ID is: %d\n", sid);
  // fprintf(stderr, "Saved to: %s\n", filename.c_str());

  return 0;
}
