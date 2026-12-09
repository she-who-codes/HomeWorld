#include "engine/core/Input.h"

namespace hw {

void Input::attach(GLFWwindow* window) {
    window_ = window;
    glfwSetWindowUserPointer(window, this);
    // Installed before Dear ImGui so its backend chains to this callback.
    glfwSetScrollCallback(window, [](GLFWwindow* w, double, double yOffset) {
        static_cast<Input*>(glfwGetWindowUserPointer(w))->pendingScroll_ += static_cast<float>(yOffset);
    });
    glfwGetCursorPos(window, &cursor_.x, &cursor_.y);
}

void Input::update() {
    previousKeys_ = keys_;
    for (int key = GLFW_KEY_SPACE; key < kKeyCount; ++key) {
        keys_[key] = glfwGetKey(window_, key) == GLFW_PRESS;
    }
    for (int button = 0; button < kButtonCount; ++button) {
        buttons_[button] = glfwGetMouseButton(window_, button) == GLFW_PRESS;
    }
    glm::dvec2 cursor;
    glfwGetCursorPos(window_, &cursor.x, &cursor.y);
    mouseDelta_ = glm::vec2(cursor - cursor_);
    cursor_ = cursor;
    scroll_ = pendingScroll_;
    pendingScroll_ = 0.0f;
}

void Input::setCaptured(bool keyboard, bool mouse) {
    keyboardCaptured_ = keyboard;
    mouseCaptured_ = mouse;
}

bool Input::down(int key) const { return !keyboardCaptured_ && keys_[key]; }

bool Input::pressed(int key) const { return !keyboardCaptured_ && keys_[key] && !previousKeys_[key]; }

bool Input::mouseDown(int button) const { return !mouseCaptured_ && buttons_[button]; }

glm::vec2 Input::mouseDelta() const { return mouseCaptured_ ? glm::vec2(0.0f) : mouseDelta_; }

float Input::scrollDelta() const { return mouseCaptured_ ? 0.0f : scroll_; }

} // namespace hw
