#include "game/ValleyScene.h"

#include <algorithm>
#include <cmath>
#include <vector>

#include <glm/gtc/matrix_transform.hpp>

#include "engine/core/Input.h"

namespace hw {

ValleyScene::ValleyScene() {
    constexpr float groundSize = 80.0f;
    physics_.addStaticBox({0.0f, -0.5f, 0.0f}, {groundSize * 0.5f, 0.5f, groundSize * 0.5f});
    const entt::entity ground = registry_.create();
    registry_.emplace<Transform>(ground, Transform{{0.0f, 0.0f, 0.0f}, {groundSize, 1.0f, groundSize}});
    registry_.emplace<Renderable>(ground, Renderable{Primitive::Ground, {0.48f, 0.72f, 0.42f}});

    addProp({6.0f, 1.5f, -4.0f}, {2.0f, 1.5f, 2.0f}, {0.62f, 0.45f, 0.30f}); // Starter Hut
    addProp(kCrateCenter, kCrateHalfExtents, {0.80f, 0.62f, 0.38f});        // Storage Crate

    constexpr float playerHeight = 1.8f;
    physics_.createCharacter(kPlayerSpawn, kPlayerRadius, playerHeight);
    player_ = registry_.create();
    registry_.emplace<PlayerTag>(player_);
    registry_.emplace<Transform>(player_, Transform{kPlayerSpawn, {kPlayerRadius * 2.0f, playerHeight, kPlayerRadius * 2.0f}});
    registry_.emplace<Renderable>(player_,
                                  Renderable{Primitive::Box, {0.95f, 0.55f, 0.65f}, {0.0f, playerHeight * 0.5f, 0.0f}});
}

void ValleyScene::addProp(glm::vec3 center, glm::vec3 halfExtents, glm::vec3 color) {
    physics_.addStaticBox(center, halfExtents);
    const entt::entity prop = registry_.create();
    registry_.emplace<Transform>(prop, Transform{center, halfExtents * 2.0f});
    registry_.emplace<Renderable>(prop, Renderable{Primitive::Box, color});
}

void ValleyScene::frameInput(const Input& input, float) {
    const glm::vec2 axis{static_cast<float>(input.down(GLFW_KEY_D)) - static_cast<float>(input.down(GLFW_KEY_A)),
                         static_cast<float>(input.down(GLFW_KEY_W)) - static_cast<float>(input.down(GLFW_KEY_S))};
    const glm::vec3 direction = camera_.groundRight() * axis.x + camera_.groundForward() * axis.y;
    intent_.move = {direction.x, direction.z};
    intent_.sprint = input.down(GLFW_KEY_LEFT_SHIFT);
    // Latched until a fixed tick consumes it, so a frame with no tick cannot drop a jump.
    intent_.jump = intent_.jump || input.pressed(GLFW_KEY_SPACE);

    if (input.mouseDown(GLFW_MOUSE_BUTTON_RIGHT)) {
        const glm::vec2 delta = input.mouseDelta();
        camera_.yaw -= delta.x * 0.005f;
        camera_.pitch = std::clamp(camera_.pitch + delta.y * 0.005f, 0.1f, 1.3f);
    }
    camera_.distance = std::clamp(camera_.distance - input.scrollDelta(), 4.0f, 30.0f);
}

void ValleyScene::fixedUpdate(float dt) {
    glm::vec2 move = intent_.move;
    if (glm::length(move) > 1.0f) {
        move = glm::normalize(move);
    }
    const float speed = intent_.sprint ? kSprintSpeed : kWalkSpeed;
    physics_.step(dt, {glm::vec3(move.x, 0.0f, move.y) * speed, intent_.jump ? kJumpSpeed : 0.0f});
    intent_.jump = false;

    Transform& transform = registry_.get<Transform>(player_);
    transform.position = physics_.characterPosition();
    if (glm::length(move) > 0.01f) {
        transform.yaw = std::atan2(move.x, move.y);
    }
}

void ValleyScene::render(Renderer& renderer, glm::ivec2 framebuffer) {
    camera_.target = registry_.get<Transform>(player_).position + glm::vec3(0.0f, 1.0f, 0.0f);

    std::vector<DrawItem> items;
    for (auto [entity, transform, renderable] : registry_.view<Transform, Renderable>().each()) {
        glm::mat4 model = glm::translate(glm::mat4(1.0f), transform.position);
        model = glm::rotate(model, transform.yaw, glm::vec3(0.0f, 1.0f, 0.0f));
        model = glm::translate(model, renderable.meshOffset);
        model = glm::scale(model, transform.scale);
        items.push_back({renderable.primitive, model, renderable.color});
    }
    renderer.render(camera_, items, framebuffer);
}

} // namespace hw
