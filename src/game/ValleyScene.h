#pragma once

#include <entt/entt.hpp>
#include <glm/glm.hpp>

#include "engine/core/Scene.h"
#include "engine/physics/PhysicsWorld.h"
#include "engine/render/Camera.h"
#include "engine/render/Renderer.h"

namespace hw {

struct Transform {
    glm::vec3 position{0.0f};
    glm::vec3 scale{1.0f};
    float yaw = 0.0f;
};

struct Renderable {
    Primitive primitive;
    glm::vec3 color;
    glm::vec3 meshOffset{0.0f}; // applied before yaw, e.g. to lift a mesh onto its feet
};

struct PlayerTag {};

// What the player wants this tick. move is a world-space XZ direction, length <= 1.
struct PlayerIntent {
    glm::vec2 move{0.0f};
    bool sprint = false;
    bool jump = false;
};

// The Milestone 0 clearing: ground, Starter Hut, Crate and a walking player.
// Simulation never touches OpenGL, so tests can run it without a window.
class ValleyScene : public Scene {
public:
    static constexpr glm::vec3 kPlayerSpawn{0.0f, 2.0f, 0.0f};
    static constexpr glm::vec3 kCrateCenter{-3.0f, 0.5f, 0.0f};
    static constexpr glm::vec3 kCrateHalfExtents{0.5f, 0.5f, 0.5f};
    static constexpr float kPlayerRadius = 0.3f;
    static constexpr float kWalkSpeed = 4.0f;
    static constexpr float kSprintSpeed = 7.0f;
    static constexpr float kJumpSpeed = 5.5f;

    ValleyScene();

    void setIntent(const PlayerIntent& intent) { intent_ = intent; }
    void frameInput(const Input& input, float frameSeconds) override;
    void fixedUpdate(float dt) override;
    void render(Renderer& renderer, glm::ivec2 framebuffer) override;

    glm::vec3 playerPosition() const { return physics_.characterPosition(); }
    bool playerOnGround() const { return physics_.characterOnGround(); }
    OrbitCamera& camera() { return camera_; }
    const entt::registry& registry() const { return registry_; }

private:
    void addProp(glm::vec3 center, glm::vec3 halfExtents, glm::vec3 color);

    PhysicsWorld physics_;
    entt::registry registry_;
    entt::entity player_ = entt::null;
    OrbitCamera camera_;
    PlayerIntent intent_;
};

} // namespace hw
