#include "engine/gl/Texture.h"

#include <stdexcept>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include "engine/gl/GlLoader.h"

using namespace hwgl;

namespace hw {

Texture::Texture(const std::filesystem::path& path) {
    stbi_set_flip_vertically_on_load(1);
    int channels = 0;
    stbi_uc* pixels = stbi_load(path.string().c_str(), &size_.x, &size_.y, &channels, 4);
    if (pixels == nullptr) {
        throw std::runtime_error("Cannot load texture " + path.string() + ": " + stbi_failure_reason());
    }

    glGenTextures(1, &id_);
    glBindTexture(GL_TEXTURE_2D, id_);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, size_.x, size_.y, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    stbi_image_free(pixels);
}

Texture::~Texture() { glDeleteTextures(1, &id_); }

void Texture::bind(unsigned unit) const {
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, id_);
}

} // namespace hw
