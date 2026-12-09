#pragma once

#include <filesystem>
#include <string>

#include <glm/glm.hpp>

namespace hw {

class Shader {
public:
    // Throws std::runtime_error if the first compile fails.
    Shader(std::filesystem::path vertexPath, std::filesystem::path fragmentPath);
    ~Shader();
    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    // Recompiles from disk. On failure the previous program stays active.
    bool reload();
    const std::string& lastError() const { return lastError_; }

    void use() const;
    void set(const char* name, int value) const;
    void set(const char* name, float value) const;
    void set(const char* name, const glm::vec3& value) const;
    void set(const char* name, const glm::mat4& value) const;

private:
    std::filesystem::path vertexPath_;
    std::filesystem::path fragmentPath_;
    unsigned program_ = 0;
    std::string lastError_;
};

} // namespace hw
