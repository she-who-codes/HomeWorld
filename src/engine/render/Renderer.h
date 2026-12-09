#pragma once

#include <filesystem>
#include <span>
#include <string>

#include <glm/glm.hpp>

#include "engine/gl/Mesh.h"
#include "engine/gl/Shader.h"
#include "engine/render/Camera.h"

namespace hw {

enum class Primitive { Box, Ground };

struct DrawItem {
    Primitive primitive;
    glm::mat4 model;
    glm::vec3 color;
};

struct RenderSettings {
    glm::vec3 sunDirection = glm::normalize(glm::vec3(-0.4f, -1.0f, -0.3f));
    glm::vec3 skyColor{0.62f, 0.80f, 0.95f};
    bool curvedHorizon = true;
    float curveStrength = 0.004f;
};

// Needs a current OpenGL 4.6 context for its whole lifetime.
class Renderer {
public:
    explicit Renderer(const std::filesystem::path& shaderDir);

    void render(const OrbitCamera& camera, std::span<const DrawItem> items, glm::ivec2 framebuffer);
    bool reloadShaders();
    const std::string& shaderError() const { return lit_.lastError(); }
    int drawCalls() const { return drawCalls_; }

    RenderSettings settings;

private:
    Shader lit_;
    Mesh box_;
    Mesh ground_;
    int drawCalls_ = 0;
};

} // namespace hw
