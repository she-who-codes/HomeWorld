#pragma once

namespace hw {

class Engine;
class ValleyScene;

class DebugOverlay {
public:
    void draw(Engine& engine, ValleyScene& scene);

    bool visible = true;
};

} // namespace hw
