#pragma once

#include <cstddef>

// Minimal OpenGL 4.6 core loader. Add a function to HWGL_FUNCTIONS when the
// renderer needs it; Dear ImGui's OpenGL backend carries its own loader.
namespace hwgl {

using GLenum = unsigned int;
using GLuint = unsigned int;
using GLint = int;
using GLsizei = int;
using GLfloat = float;
using GLboolean = unsigned char;
using GLbitfield = unsigned int;
using GLchar = char;
using GLubyte = unsigned char;
using GLsizeiptr = std::ptrdiff_t;

#if defined(_WIN32)
#define HWGL_APIENTRY __stdcall
#else
#define HWGL_APIENTRY
#endif

constexpr GLboolean GL_FALSE = 0;
constexpr GLboolean GL_TRUE = 1;
constexpr GLbitfield GL_DEPTH_BUFFER_BIT = 0x0100;
constexpr GLbitfield GL_COLOR_BUFFER_BIT = 0x4000;
constexpr GLenum GL_TRIANGLES = 0x0004;
constexpr GLenum GL_LESS = 0x0201;
constexpr GLenum GL_BACK = 0x0405;
constexpr GLenum GL_CULL_FACE = 0x0B44;
constexpr GLenum GL_DEPTH_TEST = 0x0B71;
constexpr GLenum GL_TEXTURE_2D = 0x0DE1;
constexpr GLenum GL_UNSIGNED_BYTE = 0x1401;
constexpr GLenum GL_UNSIGNED_INT = 0x1405;
constexpr GLenum GL_FLOAT = 0x1406;
constexpr GLenum GL_RGBA = 0x1908;
constexpr GLenum GL_RENDERER = 0x1F01;
constexpr GLenum GL_VERSION = 0x1F02;
constexpr GLenum GL_LINEAR = 0x2601;
constexpr GLenum GL_LINEAR_MIPMAP_LINEAR = 0x2703;
constexpr GLenum GL_TEXTURE_MAG_FILTER = 0x2800;
constexpr GLenum GL_TEXTURE_MIN_FILTER = 0x2801;
constexpr GLenum GL_TEXTURE_WRAP_S = 0x2802;
constexpr GLenum GL_TEXTURE_WRAP_T = 0x2803;
constexpr GLenum GL_REPEAT = 0x2901;
constexpr GLenum GL_RGBA8 = 0x8058;
constexpr GLenum GL_MULTISAMPLE = 0x809D;
constexpr GLenum GL_TEXTURE0 = 0x84C0;
constexpr GLenum GL_ARRAY_BUFFER = 0x8892;
constexpr GLenum GL_ELEMENT_ARRAY_BUFFER = 0x8893;
constexpr GLenum GL_STATIC_DRAW = 0x88E4;
constexpr GLenum GL_FRAGMENT_SHADER = 0x8B30;
constexpr GLenum GL_VERTEX_SHADER = 0x8B31;
constexpr GLenum GL_COMPILE_STATUS = 0x8B81;
constexpr GLenum GL_LINK_STATUS = 0x8B82;
constexpr GLenum GL_INFO_LOG_LENGTH = 0x8B84;
constexpr GLenum GL_FRAMEBUFFER_SRGB = 0x8DB9;

#define HWGL_FUNCTIONS(X)                                                                                 \
    X(void, glViewport, (GLint x, GLint y, GLsizei width, GLsizei height))                                \
    X(void, glClearColor, (GLfloat r, GLfloat g, GLfloat b, GLfloat a))                                   \
    X(void, glClear, (GLbitfield mask))                                                                   \
    X(void, glEnable, (GLenum cap))                                                                       \
    X(void, glDisable, (GLenum cap))                                                                      \
    X(void, glCullFace, (GLenum mode))                                                                    \
    X(void, glDepthFunc, (GLenum func))                                                                   \
    X(const GLubyte*, glGetString, (GLenum name))                                                         \
    X(GLuint, glCreateShader, (GLenum type))                                                              \
    X(void, glShaderSource, (GLuint shader, GLsizei count, const GLchar* const* source, const GLint* len)) \
    X(void, glCompileShader, (GLuint shader))                                                             \
    X(void, glGetShaderiv, (GLuint shader, GLenum pname, GLint* params))                                  \
    X(void, glGetShaderInfoLog, (GLuint shader, GLsizei bufSize, GLsizei* length, GLchar* log))           \
    X(void, glDeleteShader, (GLuint shader))                                                              \
    X(GLuint, glCreateProgram, ())                                                                        \
    X(void, glAttachShader, (GLuint program, GLuint shader))                                              \
    X(void, glLinkProgram, (GLuint program))                                                              \
    X(void, glGetProgramiv, (GLuint program, GLenum pname, GLint* params))                                \
    X(void, glGetProgramInfoLog, (GLuint program, GLsizei bufSize, GLsizei* length, GLchar* log))         \
    X(void, glDeleteProgram, (GLuint program))                                                            \
    X(void, glUseProgram, (GLuint program))                                                               \
    X(GLint, glGetUniformLocation, (GLuint program, const GLchar* name))                                  \
    X(void, glUniform1i, (GLint location, GLint v0))                                                      \
    X(void, glUniform1f, (GLint location, GLfloat v0))                                                    \
    X(void, glUniform3fv, (GLint location, GLsizei count, const GLfloat* value))                          \
    X(void, glUniformMatrix4fv, (GLint location, GLsizei count, GLboolean transpose, const GLfloat* value)) \
    X(void, glGenVertexArrays, (GLsizei n, GLuint* arrays))                                               \
    X(void, glBindVertexArray, (GLuint array))                                                            \
    X(void, glDeleteVertexArrays, (GLsizei n, const GLuint* arrays))                                      \
    X(void, glGenBuffers, (GLsizei n, GLuint* buffers))                                                   \
    X(void, glBindBuffer, (GLenum target, GLuint buffer))                                                 \
    X(void, glBufferData, (GLenum target, GLsizeiptr size, const void* data, GLenum usage))               \
    X(void, glDeleteBuffers, (GLsizei n, const GLuint* buffers))                                          \
    X(void, glEnableVertexAttribArray, (GLuint index))                                                    \
    X(void, glVertexAttribPointer,                                                                        \
      (GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const void* pointer)) \
    X(void, glDrawElements, (GLenum mode, GLsizei count, GLenum type, const void* indices))               \
    X(void, glGenTextures, (GLsizei n, GLuint* textures))                                                 \
    X(void, glBindTexture, (GLenum target, GLuint texture))                                               \
    X(void, glActiveTexture, (GLenum texture))                                                            \
    X(void, glTexImage2D,                                                                                 \
      (GLenum target, GLint level, GLint internalFormat, GLsizei width, GLsizei height, GLint border,     \
       GLenum format, GLenum type, const void* pixels))                                                   \
    X(void, glTexParameteri, (GLenum target, GLenum pname, GLint param))                                  \
    X(void, glGenerateMipmap, (GLenum target))                                                            \
    X(void, glDeleteTextures, (GLsizei n, const GLuint* textures))

#define HWGL_DECLARE(ret, name, params)              \
    using PFN_##name = ret(HWGL_APIENTRY*) params; \
    extern PFN_##name name;
HWGL_FUNCTIONS(HWGL_DECLARE)
#undef HWGL_DECLARE

using GlProc = void (*)();
using GlProcLoader = GlProc (*)(const char*);

// Returns false and logs each missing entry point if any function fails to load.
bool loadGl(GlProcLoader loader);

} // namespace hwgl
