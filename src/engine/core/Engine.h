#pragma once

#include <memory>
#include <optional>
#include <string>

#include "engine/audio/AudioEngine.h"
#include "engine/core/Input.h"
#include "engine/core/Scene.h"
#include "engine/render/Renderer.h"

struct GLFWwindow;

namespace hw {

struct EngineConfig {
    std::string title = "HomeWorld";
    int width = 1600;
    int height = 900;
    bool vsync = true;
    // Quit after this many frames. Lets scripts launch the game as a smoke test.
    std::optional<int> maxFrames;
};

inline constexpr float kFixedTimestep = 1.0f / 60.0f;

// Owns the window, GL context, Dear ImGui, renderer and audio.
// Throws std::runtime_error if the window or context cannot be created.
class Engine {
public:
    explicit Engine(EngineConfig config);
    ~Engine();
    Engine(const Engine&) = delete;
    Engine& operator=(const Engine&) = delete;

    int run(Scene& scene);

    Renderer& renderer() { return *renderer_; }
    AudioEngine& audio() { return audio_; }
    void requestQuit();

private:
    EngineConfig config_;
    GLFWwindow* window_ = nullptr;
    Input input_;
    std::unique_ptr<Renderer> renderer_;
    AudioEngine audio_;
};

} // namespace hw
