#pragma once

#include <filesystem>
#include <memory>

namespace hw {

// miniaudio playback. If no output device exists, the engine stays silent
// and every call is a no-op.
class AudioEngine {
public:
    AudioEngine();
    ~AudioEngine();
    AudioEngine(const AudioEngine&) = delete;
    AudioEngine& operator=(const AudioEngine&) = delete;

    bool available() const;
    bool playFile(const std::filesystem::path& path);
    // A short sine chime that fades out. Useful as a test sound before assets exist.
    void playTone(float frequencyHz, float seconds);

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace hw
