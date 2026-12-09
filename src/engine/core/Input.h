#pragma once

#include <array>

#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

namespace hw {

// Polled keyboard and mouse state, refreshed once per rendered frame.
class Input {
public:
    void attach(GLFWwindow* window);
    // Call right after glfwPollEvents().
    void update();
    // While a UI layer owns the keyboard or mouse, queries report nothing.
    void setCaptured(bool keyboard, bool mouse);

    bool down(int key) const;
    bool pressed(int key) const;
    bool mouseDown(int button) const;
    glm::vec2 mouseDelta() const;
    float scrollDelta() const;

private:
    static constexpr int kKeyCount = GLFW_KEY_LAST + 1;
    static constexpr int kButtonCount = GLFW_MOUSE_BUTTON_LAST + 1;

    GLFWwindow* window_ = nullptr;
    std::array<bool, kKeyCount> keys_{};
    std::array<bool, kKeyCount> previousKeys_{};
    std::array<bool, kButtonCount> buttons_{};
    glm::dvec2 cursor_{0.0};
    glm::vec2 mouseDelta_{0.0f};
    float pendingScroll_ = 0.0f;
    float scroll_ = 0.0f;
    bool keyboardCaptured_ = false;
    bool mouseCaptured_ = false;
};

} // namespace hw
