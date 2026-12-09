// Headless checks of the valley simulation: Jolt physics, the character
// controller and the EnTT scene, with no window or GL context.
#include <cmath>
#include <cstdio>
#include <functional>
#include <string_view>
#include <vector>

#include <nlohmann/json.hpp>

#include "engine/core/Engine.h"
#include "game/ValleyScene.h"

namespace {

int failures = 0;

void check(bool condition, std::string_view message) {
    std::printf("  [%s] %.*s\n", condition ? "pass" : "FAIL", static_cast<int>(message.size()), message.data());
    failures += condition ? 0 : 1;
}

void simulate(hw::ValleyScene& scene, float seconds, const hw::PlayerIntent& intent = {}) {
    const int ticks = static_cast<int>(std::lround(seconds / hw::kFixedTimestep));
    for (int i = 0; i < ticks; ++i) {
        scene.setIntent(intent);
        scene.fixedUpdate(hw::kFixedTimestep);
    }
}

void playerLandsOnGround() {
    hw::ValleyScene scene;
    simulate(scene, 2.0f);
    check(scene.playerOnGround(), "player is grounded after falling from spawn");
    check(std::abs(scene.playerPosition().y) < 0.05f, "player feet rest at ground height");
}

void playerWalks() {
    hw::ValleyScene scene;
    simulate(scene, 2.0f);
    simulate(scene, 1.0f, {.move = {1.0f, 0.0f}});
    const float x = scene.playerPosition().x;
    check(x > 3.5f && x < 4.5f, "walking +x for 1 s covers about walk speed");
}

void playerJumps() {
    hw::ValleyScene scene;
    simulate(scene, 2.0f);
    simulate(scene, hw::kFixedTimestep, {.jump = true});
    simulate(scene, 0.25f);
    check(scene.playerPosition().y > 0.5f, "jump lifts the player off the ground");
    simulate(scene, 2.0f);
    check(scene.playerOnGround(), "player lands again after the jump");
}

void crateBlocksPlayer() {
    hw::ValleyScene scene;
    simulate(scene, 2.0f);
    simulate(scene, 3.0f, {.move = {-1.0f, 0.0f}});
    const float crateFace = hw::ValleyScene::kCrateCenter.x + hw::ValleyScene::kCrateHalfExtents.x;
    const float closest = crateFace + hw::ValleyScene::kPlayerRadius;
    check(scene.playerPosition().x > closest - 0.05f, "crate collider stops the player");
}

void sceneHasStarterProps() {
    hw::ValleyScene scene;
    const auto view = scene.registry().view<hw::Transform, hw::Renderable>();
    check(std::distance(view.begin(), view.end()) == 4, "ground, hut, crate and player exist");
}

void jsonParses() {
    const auto config = nlohmann::json::parse(R"({"element": "Si", "species": 100})");
    check(config["element"] == "Si" && config["species"] == 100, "nlohmann/json parses a world config");
}

} // namespace

int main() {
    const std::vector<std::pair<const char*, std::function<void()>>> tests{
        {"playerLandsOnGround", playerLandsOnGround}, {"playerWalks", playerWalks},
        {"playerJumps", playerJumps},                 {"crateBlocksPlayer", crateBlocksPlayer},
        {"sceneHasStarterProps", sceneHasStarterProps}, {"jsonParses", jsonParses},
    };
    for (const auto& [name, test] : tests) {
        std::printf("%s\n", name);
        test();
    }
    std::printf("%s: %d failure(s)\n", failures == 0 ? "OK" : "FAILED", failures);
    return failures == 0 ? 0 : 1;
}
