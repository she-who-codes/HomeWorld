#include "game/DebugOverlay.h"

#include <imgui.h>

#include "engine/core/Engine.h"
#include "game/ValleyScene.h"

namespace hw {

void DebugOverlay::draw(Engine& engine, ValleyScene& scene) {
    if (!visible) {
        return;
    }
    ImGui::SetNextWindowPos(ImVec2(12, 12), ImGuiCond_FirstUseEver);
    ImGui::Begin("HomeWorld Debug (F1)", &visible, ImGuiWindowFlags_AlwaysAutoResize);

    Renderer& renderer = engine.renderer();
    ImGui::Text("%.1f FPS (%.2f ms)", ImGui::GetIO().Framerate, 1000.0f / ImGui::GetIO().Framerate);
    ImGui::Text("Draw calls: %d", renderer.drawCalls());
    ImGui::Text("Entities: %zu", scene.registry().view<entt::entity>().size());

    const glm::vec3 player = scene.playerPosition();
    ImGui::Text("Player: %.2f %.2f %.2f %s", player.x, player.y, player.z,
                scene.playerOnGround() ? "(grounded)" : "(airborne)");

    ImGui::SeparatorText("Rendering");
    ImGui::Checkbox("Curved horizon", &renderer.settings.curvedHorizon);
    ImGui::SliderFloat("Curve strength", &renderer.settings.curveStrength, 0.0f, 0.02f, "%.4f");
    ImGui::SliderFloat("Camera distance", &scene.camera().distance, 4.0f, 30.0f);
    if (ImGui::Button("Reload shaders")) {
        renderer.reloadShaders();
    }
    if (!renderer.shaderError().empty()) {
        ImGui::TextColored(ImVec4(1.0f, 0.4f, 0.4f, 1.0f), "%s", renderer.shaderError().c_str());
    }

    ImGui::SeparatorText("Audio");
    if (engine.audio().available()) {
        if (ImGui::Button("Play chime")) {
            engine.audio().playTone(660.0f, 0.8f);
        }
    } else {
        ImGui::TextDisabled("No playback device");
    }

    ImGui::End();
}

} // namespace hw
