#include "engine/core/Engine.h"

#include <algorithm>
#include <cstdio>
#include <stdexcept>

#include <GLFW/glfw3.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include "engine/gl/GlLoader.h"

namespace hw {

Engine::Engine(EngineConfig config) : config_(std::move(config)) {
    glfwSetErrorCallback([](int code, const char* message) { std::fprintf(stderr, "GLFW %d: %s\n", code, message); });
    if (!glfwInit()) {
        throw std::runtime_error("glfwInit failed");
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
    glfwWindowHint(GLFW_SAMPLES, 4);
    window_ = glfwCreateWindow(config_.width, config_.height, config_.title.c_str(), nullptr, nullptr);
    if (window_ == nullptr) {
        glfwTerminate();
        throw std::runtime_error("Cannot create an OpenGL 4.6 core window");
    }
    glfwMakeContextCurrent(window_);
    glfwSwapInterval(config_.vsync ? 1 : 0);

    if (!hwgl::loadGl(glfwGetProcAddress)) {
        glfwDestroyWindow(window_);
        glfwTerminate();
        throw std::runtime_error("OpenGL 4.6 functions failed to load");
    }
    std::printf("OpenGL %s on %s\n", reinterpret_cast<const char*>(hwgl::glGetString(hwgl::GL_VERSION)),
                reinterpret_cast<const char*>(hwgl::glGetString(hwgl::GL_RENDERER)));
    hwgl::glEnable(hwgl::GL_MULTISAMPLE);

    input_.attach(window_);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window_, true);
    ImGui_ImplOpenGL3_Init("#version 460");

    renderer_ = std::make_unique<Renderer>(std::filesystem::path(HOMEWORLD_ASSETS_DIR) / "shaders");
}

Engine::~Engine() {
    renderer_.reset();
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window_);
    glfwTerminate();
}

void Engine::requestQuit() { glfwSetWindowShouldClose(window_, GLFW_TRUE); }

int Engine::run(Scene& scene) {
    double previous = glfwGetTime();
    double accumulator = 0.0;
    int frames = 0;

    while (!glfwWindowShouldClose(window_)) {
        glfwPollEvents();
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        const ImGuiIO& io = ImGui::GetIO();
        input_.update();
        input_.setCaptured(io.WantCaptureKeyboard, io.WantCaptureMouse);

        const double now = glfwGetTime();
        const double frameSeconds = std::min(now - previous, 0.25);
        previous = now;
        accumulator += frameSeconds;

        scene.frameInput(input_, static_cast<float>(frameSeconds));
        while (accumulator >= kFixedTimestep) {
            scene.fixedUpdate(kFixedTimestep);
            accumulator -= kFixedTimestep;
        }

        glm::ivec2 framebuffer;
        glfwGetFramebufferSize(window_, &framebuffer.x, &framebuffer.y);
        scene.render(*renderer_, framebuffer);
        scene.debugUi(*this);

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window_);

        if (config_.maxFrames && ++frames >= *config_.maxFrames) {
            requestQuit();
        }
    }
    return 0;
}

} // namespace hw
