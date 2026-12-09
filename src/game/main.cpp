#include <cstdio>
#include <cstdlib>
#include <exception>
#include <string_view>

#include "engine/core/Engine.h"
#include "game/DebugOverlay.h"
#include "game/ValleyScene.h"

namespace {

class HomeWorldGame final : public hw::ValleyScene {
public:
    void frameInput(const hw::Input& input, float frameSeconds) override {
        if (input.pressed(GLFW_KEY_F1)) {
            overlay_.visible = !overlay_.visible;
        }
        ValleyScene::frameInput(input, frameSeconds);
    }

    void debugUi(hw::Engine& engine) override { overlay_.draw(engine, *this); }

private:
    hw::DebugOverlay overlay_;
};

} // namespace

// Usage: HomeWorld [--frames N]   (--frames quits after N frames, for smoke runs)
int main(int argc, char** argv) {
    hw::EngineConfig config;
    for (int i = 1; i < argc; ++i) {
        if (std::string_view(argv[i]) == "--frames" && i + 1 < argc) {
            config.maxFrames = std::atoi(argv[++i]);
        }
    }

    try {
        hw::Engine engine(config);
        HomeWorldGame game;
        return engine.run(game);
    } catch (const std::exception& error) {
        std::fprintf(stderr, "HomeWorld failed to start: %s\n", error.what());
        return EXIT_FAILURE;
    }
}
