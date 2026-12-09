#pragma once

#include <glm/glm.hpp>

namespace hw {

class Engine;
class Input;
class Renderer;

// The engine calls these in order each frame:
// frameInput once, fixedUpdate zero or more times at 60 Hz, render, then debugUi.
class Scene {
public:
    virtual ~Scene() = default;
    virtual void frameInput(const Input& input, float frameSeconds) = 0;
    virtual void fixedUpdate(float dt) = 0;
    virtual void render(Renderer& renderer, glm::ivec2 framebuffer) = 0;
    virtual void debugUi(Engine&) {}
};

} // namespace hw
