#include "engine/audio/AudioEngine.h"

#include <algorithm>
#include <cstdio>
#include <vector>

#include <miniaudio.h>

namespace hw {
namespace {

struct Tone {
    ma_waveform waveform;
    ma_sound sound;
};

} // namespace

struct AudioEngine::Impl {
    ma_engine engine{};
    bool ready = false;
    std::vector<std::unique_ptr<Tone>> tones;

    void releaseFinishedTones() {
        std::erase_if(tones, [](const std::unique_ptr<Tone>& tone) {
            if (ma_sound_is_playing(&tone->sound)) {
                return false;
            }
            ma_sound_uninit(&tone->sound);
            ma_waveform_uninit(&tone->waveform);
            return true;
        });
    }
};

AudioEngine::AudioEngine() : impl_(std::make_unique<Impl>()) {
    if (ma_engine_init(nullptr, &impl_->engine) == MA_SUCCESS) {
        impl_->ready = true;
    } else {
        std::fprintf(stderr, "Audio unavailable: no playback device\n");
    }
}

AudioEngine::~AudioEngine() {
    if (!impl_->ready) {
        return;
    }
    for (auto& tone : impl_->tones) {
        ma_sound_uninit(&tone->sound);
        ma_waveform_uninit(&tone->waveform);
    }
    ma_engine_uninit(&impl_->engine);
}

bool AudioEngine::available() const { return impl_->ready; }

bool AudioEngine::playFile(const std::filesystem::path& path) {
    return impl_->ready && ma_engine_play_sound(&impl_->engine, path.string().c_str(), nullptr) == MA_SUCCESS;
}

void AudioEngine::playTone(float frequencyHz, float seconds) {
    if (!impl_->ready) {
        return;
    }
    impl_->releaseFinishedTones();

    ma_engine& engine = impl_->engine;
    auto tone = std::make_unique<Tone>();
    const ma_waveform_config config =
        ma_waveform_config_init(ma_format_f32, ma_engine_get_channels(&engine), ma_engine_get_sample_rate(&engine),
                                ma_waveform_type_sine, 0.25, frequencyHz);
    if (ma_waveform_init(&config, &tone->waveform) != MA_SUCCESS) {
        return;
    }
    if (ma_sound_init_from_data_source(&engine, &tone->waveform, 0, nullptr, &tone->sound) != MA_SUCCESS) {
        ma_waveform_uninit(&tone->waveform);
        return;
    }
    const auto lengthMs = static_cast<ma_uint64>(seconds * 1000.0f);
    ma_sound_set_fade_in_milliseconds(&tone->sound, 1.0f, 0.0f, lengthMs);
    ma_sound_set_stop_time_in_milliseconds(&tone->sound, ma_engine_get_time_in_milliseconds(&engine) + lengthMs);
    ma_sound_start(&tone->sound);
    impl_->tones.push_back(std::move(tone));
}

} // namespace hw
