#include "engine/gl/Shader.h"

#include <fstream>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <vector>

#include <glm/gtc/type_ptr.hpp>

#include "engine/gl/GlLoader.h"

using namespace hwgl;

namespace hw {
namespace {

std::optional<std::string> readFile(const std::filesystem::path& path) {
    std::ifstream file(path, std::ios::binary);
    if (!file) {
        return std::nullopt;
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

GLuint compile(GLenum type, const std::string& source, const std::filesystem::path& path, std::string& error) {
    const GLuint shader = glCreateShader(type);
    const GLchar* text = source.c_str();
    glShaderSource(shader, 1, &text, nullptr);
    glCompileShader(shader);

    GLint ok = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (ok) {
        return shader;
    }
    GLint length = 0;
    glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);
    std::vector<GLchar> log(static_cast<size_t>(length > 0 ? length : 1));
    glGetShaderInfoLog(shader, length, nullptr, log.data());
    error = path.string() + ":\n" + log.data();
    glDeleteShader(shader);
    return 0;
}

} // namespace

Shader::Shader(std::filesystem::path vertexPath, std::filesystem::path fragmentPath)
    : vertexPath_(std::move(vertexPath)), fragmentPath_(std::move(fragmentPath)) {
    if (!reload()) {
        throw std::runtime_error(lastError_);
    }
}

Shader::~Shader() {
    if (program_ != 0) {
        glDeleteProgram(program_);
    }
}

bool Shader::reload() {
    const auto vertexSource = readFile(vertexPath_);
    const auto fragmentSource = readFile(fragmentPath_);
    if (!vertexSource || !fragmentSource) {
        lastError_ = "Cannot read " + (vertexSource ? fragmentPath_ : vertexPath_).string();
        return false;
    }

    const GLuint vs = compile(GL_VERTEX_SHADER, *vertexSource, vertexPath_, lastError_);
    if (vs == 0) {
        return false;
    }
    const GLuint fs = compile(GL_FRAGMENT_SHADER, *fragmentSource, fragmentPath_, lastError_);
    if (fs == 0) {
        glDeleteShader(vs);
        return false;
    }

    const GLuint program = glCreateProgram();
    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);
    glDeleteShader(vs);
    glDeleteShader(fs);

    GLint ok = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &ok);
    if (!ok) {
        GLint length = 0;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &length);
        std::vector<GLchar> log(static_cast<size_t>(length > 0 ? length : 1));
        glGetProgramInfoLog(program, length, nullptr, log.data());
        lastError_ = std::string("Link failed:\n") + log.data();
        glDeleteProgram(program);
        return false;
    }

    if (program_ != 0) {
        glDeleteProgram(program_);
    }
    program_ = program;
    lastError_.clear();
    return true;
}

void Shader::use() const { glUseProgram(program_); }

void Shader::set(const char* name, int value) const { glUniform1i(glGetUniformLocation(program_, name), value); }

void Shader::set(const char* name, float value) const { glUniform1f(glGetUniformLocation(program_, name), value); }

void Shader::set(const char* name, const glm::vec3& value) const {
    glUniform3fv(glGetUniformLocation(program_, name), 1, glm::value_ptr(value));
}

void Shader::set(const char* name, const glm::mat4& value) const {
    glUniformMatrix4fv(glGetUniformLocation(program_, name), 1, GL_FALSE, glm::value_ptr(value));
}

} // namespace hw
