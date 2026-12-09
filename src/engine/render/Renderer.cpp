#include "engine/render/Renderer.h"

#include "engine/gl/GlLoader.h"

using namespace hwgl;

namespace hw {

Renderer::Renderer(const std::filesystem::path& shaderDir)
    : lit_(shaderDir / "lit.vert", shaderDir / "lit.frag"), box_(makeBox()), ground_(makeGrid(96)) {}

bool Renderer::reloadShaders() { return lit_.reload(); }

void Renderer::render(const OrbitCamera& camera, std::span<const DrawItem> items, glm::ivec2 framebuffer) {
    drawCalls_ = 0;
    glViewport(0, 0, framebuffer.x, framebuffer.y);
    glClearColor(settings.skyColor.r, settings.skyColor.g, settings.skyColor.b, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    if (framebuffer.x <= 0 || framebuffer.y <= 0) {
        return;
    }

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);

    const float aspect = static_cast<float>(framebuffer.x) / static_cast<float>(framebuffer.y);
    lit_.use();
    lit_.set("uView", camera.view());
    lit_.set("uProj", camera.projection(aspect));
    lit_.set("uCameraPos", camera.position());
    lit_.set("uCurveOrigin", camera.target);
    lit_.set("uCurvedHorizon", settings.curvedHorizon ? 1 : 0);
    lit_.set("uCurveStrength", settings.curveStrength);
    lit_.set("uSunDir", settings.sunDirection);
    lit_.set("uSkyColor", settings.skyColor);

    for (const DrawItem& item : items) {
        lit_.set("uModel", item.model);
        lit_.set("uColor", item.color);
        (item.primitive == Primitive::Box ? box_ : ground_).draw();
        ++drawCalls_;
    }
    glDisable(GL_CULL_FACE);
}

} // namespace hw
