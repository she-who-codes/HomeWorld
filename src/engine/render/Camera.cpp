#include "engine/render/Camera.h"

#include <cmath>

#include <glm/gtc/matrix_transform.hpp>

namespace hw {

glm::vec3 OrbitCamera::position() const {
    const glm::vec3 offset{std::cos(pitch) * std::sin(yaw), std::sin(pitch), std::cos(pitch) * std::cos(yaw)};
    return target + offset * distance;
}

glm::mat4 OrbitCamera::view() const { return glm::lookAt(position(), target, glm::vec3(0.0f, 1.0f, 0.0f)); }

glm::mat4 OrbitCamera::projection(float aspect) const { return glm::perspective(fovY, aspect, 0.1f, 500.0f); }

glm::vec3 OrbitCamera::groundForward() const { return {-std::sin(yaw), 0.0f, -std::cos(yaw)}; }

glm::vec3 OrbitCamera::groundRight() const { return glm::cross(groundForward(), glm::vec3(0.0f, 1.0f, 0.0f)); }

} // namespace hw
