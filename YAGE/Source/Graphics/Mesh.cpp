#include "Mesh.h"
#include <QDebug>
#include <cmath>
#include <stdexcept>
#include <glm/gtc/constants.hpp>

namespace YAGE::Graphics {
using namespace std;

void Vertex::calculateTangentsAndBitangents(vector<Vertex>& vertices, vector<unsigned int>& indices) {
    if (vertices.empty()) return;

    /* 全部初始化为 0 */
    for (auto& vertex: vertices) {
        vertex.tangent   = glm::vec3(0.0f);
        vertex.bitangent = glm::vec3(0.0f);
    }

    /* 遍历三角形，计算并累加 T 和 B */
    size_t triangleCount = 0;
    bool   indexed       = !indices.empty();
    if (indexed) {
        if (indices.size() % 3 != 0) {
            qCritical() << "Indices size is not a multiple of 3 for indexed drawing.";
            return;
        }
        triangleCount = indices.size() / 3;
    } else {
        if (vertices.size() % 3 != 0) {
            qCritical() << "Vertices size is not a multiple of 3 for non-indexed drawing.";
            return;
        }
        triangleCount = vertices.size() / 3;
    }
    for (size_t i = 0; i < triangleCount; ++i) {
        // 获取三角形的三个顶点索引
        size_t iv0 = indexed ? indices[i * 3 + 0] : i * 3 + 0;
        size_t iv1 = indexed ? indices[i * 3 + 1] : i * 3 + 1;
        size_t iv2 = indexed ? indices[i * 3 + 2] : i * 3 + 2;

        // 获取对顶点的引用
        const glm::vec3& pos0 = vertices[iv0].position;
        const glm::vec3& pos1 = vertices[iv1].position;
        const glm::vec3& pos2 = vertices[iv2].position;

        const glm::vec2& uv0 = vertices[iv0].texCoord;
        const glm::vec2& uv1 = vertices[iv1].texCoord;
        const glm::vec2& uv2 = vertices[iv2].texCoord;

        // 计算边向量
        glm::vec3 edge1 = pos1 - pos0;
        glm::vec3 edge2 = pos2 - pos0;

        // 计算 UV 差值向量
        glm::vec2 deltaUV1 = uv1 - uv0;
        glm::vec2 deltaUV2 = uv2 - uv0;

        // 计算行列式来求解 T 和 B
        float f = 1.0f / (deltaUV1.x * deltaUV2.y - deltaUV2.x * deltaUV1.y);

        // 如果 UV 坐标重叠或共线，f 可能会趋近于无限大，导致 NaN 或 Inf。
        // 在这种情况下，跳过这个三角形，或者给出一个默认的 TBN 基础。
        // 使用一个小的 epsilon 值进行检查。
        if (glm::abs(deltaUV1.x * deltaUV2.y - deltaUV2.x * deltaUV1.y) < glm::epsilon<float>()) {
            // Degenerate UVs, skip this triangle's tangent/bitangent calculation
            continue;
        }

        glm::vec3 tangent;
        glm::vec3 bitangent;

        tangent.x = f * (deltaUV2.y * edge1.x - deltaUV1.y * edge2.x);
        tangent.y = f * (deltaUV2.y * edge1.y - deltaUV1.y * edge2.y);
        tangent.z = f * (deltaUV2.y * edge1.z - deltaUV1.y * edge2.z);

        bitangent.x = f * (-deltaUV2.x * edge1.x + deltaUV1.x * edge2.x);
        bitangent.y = f * (-deltaUV2.x * edge1.y + deltaUV1.x * edge2.y);
        bitangent.z = f * (-deltaUV2.x * edge1.z + deltaUV1.x * edge2.z);

        // 将计算出的切线和副切线累加到对应顶点的属性中
        // 注意：这里是对 `vertices[ivX].tangent` 和 `vertices[ivX].bitangent` 直接修改
        vertices[iv0].tangent += tangent;
        vertices[iv1].tangent += tangent;
        vertices[iv2].tangent += tangent;

        vertices[iv0].bitangent += bitangent;
        vertices[iv1].bitangent += bitangent;
        vertices[iv2].bitangent += bitangent;
    }

    /* 正交化和标准化 */
    for (auto& vertex: vertices) {
        // Gram-Schmidt 正交化过程：
        // 1. 从切线中减去它在法线方向上的分量，使其与法线正交。
        // 2. 标准化切线。
        // 3. 计算副切线：法线和切线的叉积。
        // 4. 标准化副切线。

        // 确保法线不为零向量，避免除以零
        if (glm::length(vertex.normal) < glm::epsilon<float>()) {
            // If normal is degenerate, skip or set default tangent/bitangent
            vertex.tangent   = glm::vec3(1.0f, 0.0f, 0.0f);  // Default tangent
            vertex.bitangent = glm::vec3(0.0f, 1.0f, 0.0f);  // Default bitangent
            continue;
        }

        // Gram-Schmidt orthogonalization for tangent
        // T' = T - dot(T, N) * N
        glm::vec3 T = glm::normalize(
            vertex.tangent - glm::dot(vertex.tangent, vertex.normal) * vertex.normal
        );

        // Ensure T is not degenerate after orthogonalization
        if (glm::length(T) < glm::epsilon<float>()) {
            // Fallback if tangent becomes zero after orthogonalization
            // Try to make a tangent perpendicular to the normal and a bitangent
            // This might not be perfectly aligned with UVs, but is better than a zero vector.
            glm::vec3 tempTangent = glm::vec3(1.0f, 0.0f, 0.0f);
            if (glm::abs(glm::dot(tempTangent, vertex.normal)) >
                0.9f) {  // If tangent is close to normal
                tempTangent = glm::vec3(0.0f, 1.0f, 0.0f);
            }
            T = glm::normalize(tempTangent - glm::dot(tempTangent, vertex.normal) * vertex.normal);
        }

        // Calculate bitangent as cross product of normal and tangent
        // This ensures T, B, N form an orthogonal basis
        glm::vec3 B = glm::cross(vertex.normal, T);

        // Optional: Check handedness and flip bitangent if necessary
        // This is important if your normal mapping texture's bitangents were calculated assuming a specific winding order.
        float handedness =
            glm::dot(glm::cross(vertex.normal, T), vertex.bitangent) < 0.0f ? -1.0f : 1.0f;
        B *= handedness;  // Apply to B calculated from N and T, or to the accumulated bitangent

        // Normalize the bitangent
        // It's already orthogonal to T and N by construction (cross product)
        B = glm::normalize(B);

        // Assign the calculated tangent and bitangent
        vertex.tangent   = T;
        vertex.bitangent = B;
    }
}

Mesh::Mesh(vector<Vertex> vertices, vector<unsigned int> indices) {
    setData(std::move(vertices), std::move(indices));
}

Mesh::Mesh(vector<Vertex> vertices, vector<unsigned int> indices, shared_ptr<Material> material)
    : Mesh(std::move(vertices), std::move(indices)) {
    if (material) {
        setSubMeshes({SubMesh{0, indexCount(), std::move(material)}});
    }
}

Mesh::Mesh(vector<Vertex> vertices, vector<unsigned int> indices, vector<SubMesh> subMeshes)
    : Mesh(std::move(vertices), std::move(indices)) {
    setSubMeshes(std::move(subMeshes));
}

Mesh::~Mesh() {
    release();
}

Mesh::Mesh(Mesh&& other) noexcept {
    copyFrom(other);
    m_vertices  = std::move(other.m_vertices);
    m_indices   = std::move(other.m_indices);
    m_subMeshes = std::move(other.m_subMeshes);
    other.clear();
}

Mesh& Mesh::operator=(Mesh&& other) noexcept {
    if (this != &other) {
        release();
        copyFrom(other);
        m_vertices  = std::move(other.m_vertices);
        m_indices   = std::move(other.m_indices);
        m_subMeshes = std::move(other.m_subMeshes);
        other.clear();
    }
    return *this;
}

void Mesh::setData(vector<Vertex> vertices, vector<unsigned int> indices) {
    if (vertices.empty()) {
        throw invalid_argument("Vertices array cannot be empty");
    }

    m_vertices = std::move(vertices);
    m_indices  = std::move(indices);

    if (m_vao == 0) init();  // 确保 VAO、VBO 和 EBO 已经初始化

    unsigned int vertexCount = m_vertices.size();
    unsigned int indexCount  = m_indices.size();

    glBindVertexArray(m_vao);

    /* 设置 VBO */
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, vertexCount * sizeof(Vertex), m_vertices.data(), GL_STATIC_DRAW);

    /* 设置输入参数格式 */
    glEnableVertexAttribArray(0);  // position
    glVertexAttribPointer(
        0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position)
    );

    glEnableVertexAttribArray(1);  // normal
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));

    glEnableVertexAttribArray(2);  // uv
    glVertexAttribPointer(
        2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texCoord)
    );

    glEnableVertexAttribArray(3);  // tangent
    glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, tangent));

    glEnableVertexAttribArray(4);  // bitangent
    glVertexAttribPointer(
        4, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, bitangent)
    );

    /* 设置 EBO（如果有） */
    if (!m_indices.empty()) {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
        glBufferData(
            GL_ELEMENT_ARRAY_BUFFER, indexCount * sizeof(unsigned int), m_indices.data(), GL_STATIC_DRAW
        );
    }

    /* 注意先解绑 VAO 再解绑 VBO */
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void Mesh::setSubMeshes(vector<SubMesh> subMeshes) {
    m_subMeshes = std::move(subMeshes);
}

void Mesh::draw(BeforeDCCallback callback) const {
    unsigned int vertexCount = m_vertices.size();
    unsigned int indexCount  = m_indices.size();
    if (m_vao == 0 || vertexCount == 0) return;  // 没有可绘制的数据
    assert(m_ebo != 0 && "EBO must be initialized.");

    glBindVertexArray(m_vao);
    if (m_subMeshes.empty()) {  // 没有 subMeshes，使用默认材质绘制整个网格
        Material& material = *Material::defaultMaterial();
        material.use();
        if (callback) callback(material);

        /* draw call */
        if (indexCount > 0) {
            glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);
        } else {
            glDrawArrays(GL_TRIANGLES, 0, vertexCount);
        }
    } else {  // 有 subMeshes，遍历并使用各自的材质绘制它们
        for (const auto& subMesh: m_subMeshes) {
            if (subMesh.m_material) {
                subMesh.m_material->use();
                if (callback) callback(*subMesh.m_material);
            } else {
                qWarning() << "sub mesh has no material.";
                Material::defaultMaterial()->use();
                if (callback) callback(*Material::defaultMaterial());
            }

            /* draw call */
            if (indexCount > 0 && subMesh.m_indexCount > 0) {
                glDrawElements(
                    GL_TRIANGLES, subMesh.m_indexCount, GL_UNSIGNED_INT,
                    reinterpret_cast<void*>(subMesh.m_indexOffset)
                );
            } else {
                assert(
                    subMesh.m_indexCount == 0 &&
                    "SubMesh index count must be zero if no EBO is "
                    "used."
                );
                glDrawArrays(GL_TRIANGLES, 0, vertexCount);
                break;
            }
        }
    }
    glBindVertexArray(0);
}

void Mesh::draw(shared_ptr<Material> material, BeforeDCCallback callback) const {
    unsigned int vertexCount = m_vertices.size();
    unsigned int indexCount  = m_indices.size();
    if (m_vao == 0 || vertexCount == 0) return;  // 没有可绘制的数据
    assert(m_ebo != 0 && "EBO must be initialized.");

    glBindVertexArray(m_vao);
    if (m_subMeshes.empty()) {  // 没有 subMeshes，使用默认材质绘制整个网格
        material->use();
        if (callback) callback(*material);

        /* draw call */
        if (indexCount > 0) {
            glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);
        } else {
            glDrawArrays(GL_TRIANGLES, 0, vertexCount);
        }
    } else {  // 有 subMeshes，遍历并使用各自的材质绘制它们
        for (const auto& subMesh: m_subMeshes) {
            material->use();
            if (callback) callback(*material);

            /* draw call */
            if (indexCount > 0 && subMesh.m_indexCount > 0) {
                glDrawElements(
                    GL_TRIANGLES, subMesh.m_indexCount, GL_UNSIGNED_INT,
                    reinterpret_cast<void*>(subMesh.m_indexOffset)
                );
            } else {
                assert(
                    subMesh.m_indexCount == 0 &&
                    "SubMesh index count must be zero if no EBO is "
                    "used."
                );
                glDrawArrays(GL_TRIANGLES, 0, vertexCount);
                break;
            }
        }
    }
    glBindVertexArray(0);
}

void Mesh::init() {
    glGenVertexArrays(1, &m_vao);
    glGenBuffers(1, &m_vbo);
    glGenBuffers(1, &m_ebo);
}

void Mesh::clear() noexcept {
    m_vao = 0;
    m_vbo = 0;
    m_ebo = 0;
    m_vertices.clear();
    m_indices.clear();
    m_subMeshes.clear();
}

void Mesh::release() {
    if (m_ebo != 0) glDeleteBuffers(1, &m_ebo);
    if (m_vbo != 0) glDeleteBuffers(1, &m_vbo);
    if (m_vao != 0) glDeleteVertexArrays(1, &m_vao);
    clear();
}

void Mesh::copyFrom(const Mesh& other) noexcept {
    m_vao = other.m_vao;
    m_vbo = other.m_vbo;
    m_ebo = other.m_ebo;
}

/*====-------------- InstanceMeshBase --------------====*/

InstanceMeshBase::InstanceMeshBase(std::vector<Vertex> vertices, std::vector<unsigned int> indices)
    : Mesh(std::move(vertices), std::move(indices)) { }

InstanceMeshBase::InstanceMeshBase(
    std::vector<Vertex>       vertices,
    std::vector<unsigned int> indices,
    shared_ptr<Material>      material
)
    : Mesh(std::move(vertices), std::move(indices), std::move(material)) { }

InstanceMeshBase::InstanceMeshBase(
    std::vector<Vertex>       vertices,
    std::vector<unsigned int> indices,
    std::vector<SubMesh>      subMeshes
)
    : Mesh(std::move(vertices), std::move(indices), std::move(subMeshes)) { }

InstanceMeshBase::InstanceMeshBase(InstanceMeshBase&& other) noexcept
    : Mesh(std::move(other)), m_instanceVbos(std::move(other.m_instanceVbos)) {
    m_instanceCount       = other.m_instanceCount;
    other.m_instanceCount = 0;
}

InstanceMeshBase& InstanceMeshBase::operator=(InstanceMeshBase&& other) noexcept {
    if (this != &other) {
        Mesh::operator=(std::move(other));
        m_instanceVbos        = std::move(other.m_instanceVbos);
        m_instanceCount       = other.m_instanceCount;
        other.m_instanceCount = 0;
    }
    return *this;
}

void InstanceMeshBase::drawInstance(BeforeDCCallback callback) const {
    unsigned int vertexCount = m_vertices.size();
    unsigned int indexCount  = m_indices.size();
    if (m_vao == 0 || vertexCount == 0 || m_instanceCount == 0) {
        qDebug() << "InstanceMeshBase: No data to draw." << "vao" << m_vao
                 << "vertexCount:" << vertexCount << "instanceCount:" << m_instanceCount;
        return;
    }

    glBindVertexArray(m_vao);
    if (m_subMeshes.empty()) {  // 没有 subMeshes，使用默认材质绘制整个网格
        Material& material = *Material::defaultMaterial();
        material.use();
        if (callback) callback(material);

        /* draw call */
        if (indexCount > 0) {
            glDrawElementsInstanced(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0, m_instanceCount);
        } else {
            glDrawArraysInstanced(GL_TRIANGLES, 0, vertexCount, m_instanceCount);
        }
    } else {  // 有 subMeshes，遍历并使用各自的材质绘制它们
        for (const auto& subMesh: m_subMeshes) {
            if (subMesh.m_material) {
                subMesh.m_material->use();
                if (callback) callback(*subMesh.m_material);
            } else {
                qWarning() << "sub mesh has no material.";
                Material::defaultMaterial()->use();
                if (callback) callback(*Material::defaultMaterial());
            }

            /* draw call */
            if (indexCount > 0 && subMesh.m_indexCount > 0) {
                // glDrawElements(
                //     GL_TRIANGLES, subMesh.m_indexCount, GL_UNSIGNED_INT,
                //     reinterpret_cast<void*>(subMesh.m_indexOffset)
                // );
                glDrawElementsInstanced(
                    GL_TRIANGLES, subMesh.m_indexCount, GL_UNSIGNED_INT,
                    reinterpret_cast<void*>(subMesh.m_indexOffset), m_instanceCount
                );
            } else {
                assert(
                    subMesh.m_indexCount == 0 &&
                    "SubMesh index count must be zero if no EBO "
                    "is used."
                );
                glDrawArraysInstanced(GL_TRIANGLES, 0, vertexCount, m_instanceCount);
                break;
            }
        }
    }
    glBindVertexArray(0);
}

/*====-------------- ModelInstanceMesh --------------====*/

void ModelInstanceMesh::setInstanceData(const vector<glm::mat4>& modelMatrixs) {
    if (modelMatrixs.empty()) throw std::invalid_argument("Model matrix array cannot be empty");
    GLuint instanceVbo;
    if (m_instanceVbos.empty()) {
        glGenBuffers(1, &instanceVbo);
        m_instanceVbos.push_back(instanceVbo);
    } else {
        instanceVbo = m_instanceVbos[0];
    }

    m_instanceCount = modelMatrixs.size();

    glBindVertexArray(m_vao);

    glBindBuffer(GL_ARRAY_BUFFER, instanceVbo);
    glBufferData(
        GL_ARRAY_BUFFER, modelMatrixs.size() * sizeof(glm::mat4), modelMatrixs.data(), GL_STATIC_DRAW
    );

    // 设置实例化顶点属性指针
    GLuint startLocation = 5;
    for (unsigned int i = 0; i < 4; ++i) {
        glEnableVertexAttribArray(startLocation + i);
        glVertexAttribPointer(
            startLocation + i, 4, GL_FLOAT, GL_FALSE, sizeof(glm::mat4),
            (void*)(sizeof(float) * 4 * i)
        );
        glVertexAttribDivisor(startLocation + i, 1);  // 每个实例使用一次数据
    }

    glBindVertexArray(0);
}

/*====-------------- DebugArrowMesh --------------====*/

void DebugArrowMesh::
    setInstanceData(const vector<glm::mat4>& modelMatrixs, const vector<glm::vec3>& colors) {
    if (modelMatrixs.empty() || colors.empty())
        throw std::invalid_argument("input array cannot be empty");
    if (modelMatrixs.size() != colors.size())
        throw std::invalid_argument("Model matrix and color arrays must have the same size");
    GLuint modelVbo;
    GLuint colorVbo;
    if (m_instanceVbos.empty()) {
        glGenBuffers(1, &modelVbo);
        glGenBuffers(1, &colorVbo);
        m_instanceVbos.push_back(modelVbo);
        m_instanceVbos.push_back(colorVbo);
    } else {
        modelVbo = m_instanceVbos[0];
        colorVbo = m_instanceVbos[1];
    }

    m_instanceCount = modelMatrixs.size();

    glBindVertexArray(m_vao);

    // 设置 instance matrix
    glBindBuffer(GL_ARRAY_BUFFER, modelVbo);
    glBufferData(
        GL_ARRAY_BUFFER, modelMatrixs.size() * sizeof(glm::mat4), modelMatrixs.data(), GL_STATIC_DRAW
    );
    GLuint startLocation = 5;
    for (unsigned int i = 0; i < 4; ++i) {
        glEnableVertexAttribArray(startLocation + i);
        glVertexAttribPointer(
            startLocation + i, 4, GL_FLOAT, GL_FALSE, sizeof(glm::mat4),
            (void*)(sizeof(float) * 4 * i)
        );
        glVertexAttribDivisor(startLocation + i, 1);  // 每个实例使用一次数据
    }

    // 设置 colors
    glBindBuffer(GL_ARRAY_BUFFER, colorVbo);
    glBufferData(GL_ARRAY_BUFFER, colors.size() * sizeof(glm::vec3), colors.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(startLocation + 4);
    glVertexAttribPointer(startLocation + 4, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void*)0);
    glVertexAttribDivisor(startLocation + 4, 1);  // 每个实例使用一次颜色数据

    // qDebug() << "set DebugArrowMesh data, instance count:" << m_instanceCount;

    glBindVertexArray(0);
}

}  // namespace YAGE::Graphics
