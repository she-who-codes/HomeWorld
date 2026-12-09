#pragma once

#include <glm/glm.hpp>

namespace hw {

// Third-person camera orbiting a target point. Angles are in radians.
struct OrbitCamera {
    glm::vec3 target{0.0f, 1.0f, 0.0f};
    float yaw = 0.6f;
    float pitch = 0.5f;
    float distance = 12.0f;
    float fovY = glm::radians(50.0f);

    glm::vec3 position() const;
    glm::mat4 view() const;
    glm::mat4 projection(float aspect) const;
    // Unit vectors on the XZ plane, for camera-relative movement.
    glm::vec3 groundForward() const;
    glm::vec3 groundRight() const;
};

} // namespace hw
