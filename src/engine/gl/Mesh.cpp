#include "engine/gl/Mesh.h"

#include <array>
#include <cstddef>

#define CGLTF_IMPLEMENTATION
#include <cgltf.h>

#include "engine/gl/GlLoader.h"

using namespace hwgl;

namespace hw {

MeshData makeBox() {
    struct Face {
        glm::vec3 normal, u, v;
    };
    constexpr std::array<Face, 6> faces{{
        {{1, 0, 0}, {0, 0, -1}, {0, 1, 0}},
        {{-1, 0, 0}, {0, 0, 1}, {0, 1, 0}},
        {{0, 1, 0}, {1, 0, 0}, {0, 0, -1}},
        {{0, -1, 0}, {1, 0, 0}, {0, 0, 1}},
        {{0, 0, 1}, {1, 0, 0}, {0, 1, 0}},
        {{0, 0, -1}, {-1, 0, 0}, {0, 1, 0}},
    }};

    MeshData mesh;
    for (const Face& face : faces) {
        const auto base = static_cast<std::uint32_t>(mesh.vertices.size());
        const glm::vec3 center = face.normal * 0.5f;
        mesh.vertices.push_back({center - face.u * 0.5f - face.v * 0.5f, face.normal});
        mesh.vertices.push_back({center + face.u * 0.5f - face.v * 0.5f, face.normal});
        mesh.vertices.push_back({center + face.u * 0.5f + face.v * 0.5f, face.normal});
        mesh.vertices.push_back({center - face.u * 0.5f + face.v * 0.5f, face.normal});
        mesh.indices.insert(mesh.indices.end(), {base, base + 1, base + 2, base, base + 2, base + 3});
    }
    return mesh;
}

MeshData makeGrid(int cellsPerSide) {
    MeshData mesh;
    const int n = cellsPerSide;
    for (int z = 0; z <= n; ++z) {
        for (int x = 0; x <= n; ++x) {
            const glm::vec3 position{static_cast<float>(x) / n - 0.5f, 0.0f, static_cast<float>(z) / n - 0.5f};
            mesh.vertices.push_back({position, {0, 1, 0}});
        }
    }
    const auto row = static_cast<std::uint32_t>(n + 1);
    for (std::uint32_t z = 0; z < static_cast<std::uint32_t>(n); ++z) {
        for (std::uint32_t x = 0; x < static_cast<std::uint32_t>(n); ++x) {
            const std::uint32_t i = z * row + x;
            mesh.indices.insert(mesh.indices.end(), {i, i + row, i + 1, i + 1, i + row, i + row + 1});
        }
    }
    return mesh;
}

std::optional<MeshData> loadGltfMesh(const std::filesystem::path& path) {
    cgltf_options options{};
    cgltf_data* data = nullptr;
    const std::string file = path.string();
    if (cgltf_parse_file(&options, file.c_str(), &data) != cgltf_result_success) {
        return std::nullopt;
    }
    std::optional<MeshData> result;
    if (cgltf_load_buffers(&options, data, file.c_str()) == cgltf_result_success && data->meshes_count > 0 &&
        data->meshes[0].primitives_count > 0) {
        const cgltf_primitive& primitive = data->meshes[0].primitives[0];
        const cgltf_accessor* positions = nullptr;
        const cgltf_accessor* normals = nullptr;
        for (cgltf_size i = 0; i < primitive.attributes_count; ++i) {
            const cgltf_attribute& attribute = primitive.attributes[i];
            if (attribute.type == cgltf_attribute_type_position) {
                positions = attribute.data;
            } else if (attribute.type == cgltf_attribute_type_normal) {
                normals = attribute.data;
            }
        }
        if (positions != nullptr) {
            MeshData mesh;
            mesh.vertices.resize(positions->count, Vertex{{}, {0, 1, 0}});
            for (cgltf_size i = 0; i < positions->count; ++i) {
                cgltf_accessor_read_float(positions, i, &mesh.vertices[i].position.x, 3);
                if (normals != nullptr) {
                    cgltf_accessor_read_float(normals, i, &mesh.vertices[i].normal.x, 3);
                }
            }
            if (primitive.indices != nullptr) {
                for (cgltf_size i = 0; i < primitive.indices->count; ++i) {
                    mesh.indices.push_back(static_cast<std::uint32_t>(cgltf_accessor_read_index(primitive.indices, i)));
                }
            } else {
                for (cgltf_size i = 0; i < positions->count; ++i) {
                    mesh.indices.push_back(static_cast<std::uint32_t>(i));
                }
            }
            result = std::move(mesh);
        }
    }
    cgltf_free(data);
    return result;
}

Mesh::Mesh(const MeshData& data) : indexCount_(static_cast<int>(data.indices.size())) {
    glGenVertexArrays(1, &vao_);
    glGenBuffers(1, &vbo_);
    glGenBuffers(1, &ebo_);

    glBindVertexArray(vao_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(data.vertices.size() * sizeof(Vertex)), data.vertices.data(),
                 GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo_);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, static_cast<GLsizeiptr>(data.indices.size() * sizeof(std::uint32_t)),
                 data.indices.data(), GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          reinterpret_cast<const void*>(offsetof(Vertex, position)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          reinterpret_cast<const void*>(offsetof(Vertex, normal)));
    glBindVertexArray(0);
}

Mesh::~Mesh() {
    glDeleteBuffers(1, &ebo_);
    glDeleteBuffers(1, &vbo_);
    glDeleteVertexArrays(1, &vao_);
}

void Mesh::draw() const {
    glBindVertexArray(vao_);
    glDrawElements(GL_TRIANGLES, indexCount_, GL_UNSIGNED_INT, nullptr);
}

} // namespace hw
