#pragma once

#include <filesystem>

#include <glm/glm.hpp>

namespace hw {

class Texture {
public:
    // Loads an RGBA8 texture with mipmaps. Throws std::runtime_error on failure.
    explicit Texture(const std::filesystem::path& path);
    ~Texture();
    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    void bind(unsigned unit) const;
    glm::ivec2 size() const { return size_; }

private:
    unsigned id_ = 0;
    glm::ivec2 size_{0};
};

} // namespace hw
