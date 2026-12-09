#pragma once

#include <cstdint>
#include <filesystem>
#include <optional>
#include <vector>

#include <glm/glm.hpp>

namespace hw {

struct Vertex {
    glm::vec3 position;
    glm::vec3 normal;
};

// CPU-side geometry. Building and loading it needs no GL context.
struct MeshData {
    std::vector<Vertex> vertices;
    std::vector<std::uint32_t> indices;
};

// Unit cube centered on the origin.
MeshData makeBox();
// Unit square on the XZ plane, split into cells so vertex shaders can bend it.
MeshData makeGrid(int cellsPerSide);
// First primitive of the first mesh in a .gltf or .glb file.
std::optional<MeshData> loadGltfMesh(const std::filesystem::path& path);

class Mesh {
public:
    explicit Mesh(const MeshData& data);
    ~Mesh();
    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;

    void draw() const;

private:
    unsigned vao_ = 0;
    unsigned vbo_ = 0;
    unsigned ebo_ = 0;
    int indexCount_ = 0;
};

} // namespace hw
