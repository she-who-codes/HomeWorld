#pragma once

#include <memory>

#include <glm/glm.hpp>

namespace hw {

struct CharacterInput {
    glm::vec3 horizontalVelocity{0.0f}; // y is ignored
    float jumpSpeed = 0.0f;             // > 0 jumps if the character is grounded
};

// Jolt Physics world with static colliders and one CharacterVirtual player.
// Jolt types stay inside the .cpp so callers only see glm.
class PhysicsWorld {
public:
    PhysicsWorld();
    ~PhysicsWorld();
    PhysicsWorld(const PhysicsWorld&) = delete;
    PhysicsWorld& operator=(const PhysicsWorld&) = delete;

    void addStaticBox(glm::vec3 center, glm::vec3 halfExtents);
    // Capsule standing on its feet at feetPosition.
    void createCharacter(glm::vec3 feetPosition, float radius, float height);

    void step(float dt, const CharacterInput& input);

    glm::vec3 characterPosition() const;
    bool characterOnGround() const;

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace hw
