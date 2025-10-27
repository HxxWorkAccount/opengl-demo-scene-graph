#pragma once

#include <string>
#include <vector>
#include <memory>
#include <functional>
#include <initializer_list>
#include "glad/glad.h"
#include "Material.h"
#include "Utils/EventEmitter.h"

namespace YAGE::Graphics {
using std::shared_ptr;
using std::string;
using std::unique_ptr;
using std::vector;

struct Vertex
{
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 texCoord;
    glm::vec3 tangent   = {0.0f, 0.0f, 0.0f};  // 切线
    glm::vec3 bitangent = {0.0f, 0.0f, 0.0f};  // 副切线

    static void
    calculateTangentsAndBitangents(vector<Vertex>& vertices, vector<unsigned int>& indices);
};

struct SubMesh
{
    unsigned int         m_indexOffset;  // ebo 起始偏移量
    unsigned int         m_indexCount;   // submesh 占用的 ebo 索引数量
    shared_ptr<Material> m_material;
};

/* 注：日后如果发展出使用不同技术的 Mesh，则抽象出一个 MeshBase，再继承 */

/* 不共享 VBO，VAO 使用完全相同的输入参数格式 */
class Mesh
{
public:
    using BeforeDCCallback = std::function<void(const Material&)>;

protected:
    GLuint               m_vao = 0;
    GLuint               m_vbo = 0;
    GLuint               m_ebo = 0;
    vector<Vertex>       m_vertices;  // 顶点数据
    vector<unsigned int> m_indices;   // 索引数据

    std::vector<SubMesh> m_subMeshes{};  // submesh 列表

public:
    Mesh() { }
    Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices);
    Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices, shared_ptr<Material> material);
    Mesh(
        std::vector<Vertex>       vertices,
        std::vector<unsigned int> indices,
        std::vector<SubMesh>      subMeshes
    );
    virtual ~Mesh();
    Mesh(Mesh&& other) noexcept;
    Mesh& operator=(Mesh&& other) noexcept;

    void setData(std::vector<Vertex> vertices, std::vector<unsigned int> indices);
    void setSubMeshes(std::vector<SubMesh> subMeshes);
    void draw(BeforeDCCallback callback = nullptr) const;
    void draw(shared_ptr<Material> material, BeforeDCCallback callback = nullptr) const;

    const vector<Vertex>& vertices() const {
        return m_vertices;
    }
    const vector<unsigned int>& indices() const {
        return m_indices;
    }
    unsigned int vertexCount() const {
        return m_vertices.size();
    }
    unsigned int indexCount() const {
        return m_indices.size();
    }

    size_t subMeshCount() const {
        return m_subMeshes.size();
    }
    shared_ptr<Material> material() const {
        if (m_subMeshes.empty()) {
            return Material::defaultMaterial();  // 如果没有 subMeshes，返回默认材质
        }
        return m_subMeshes[0].m_material;  // 返回第一个 subMesh 的材质
    }
    shared_ptr<Material> getMaterial(size_t index) const {
        if (index < m_subMeshes.size()) {
            return m_subMeshes[index].m_material;
        }
        return nullptr;  // 如果索引越界，返回 nullptr
    }

    bool translucent() const {
        for (const auto& subMesh: m_subMeshes) {
            if (subMesh.m_material && subMesh.m_material->albedo &&
                subMesh.m_material->albedo->format() == GL_RGBA) {
                return true;  // 如果有任意一个材质的 albedo 使用了 RGBA，则返回 true
            }
        }
        return false;
    }

    /*====-------------- Management --------------====*/
private:
    void init();
    void clear() noexcept;
    void release();
    void copyFrom(const Mesh& other) noexcept;
};

class InstanceMeshBase : public Mesh
{
protected:
    vector<GLuint> m_instanceVbos;
    size_t         m_instanceCount = 0;  // 实例数量

public:
    InstanceMeshBase(): Mesh() { }
    InstanceMeshBase(std::vector<Vertex> vertices, std::vector<unsigned int> indices);
    InstanceMeshBase(
        std::vector<Vertex>       vertices,
        std::vector<unsigned int> indices,
        shared_ptr<Material>      material
    );
    InstanceMeshBase(
        std::vector<Vertex>       vertices,
        std::vector<unsigned int> indices,
        std::vector<SubMesh>      subMeshes
    );
    InstanceMeshBase(InstanceMeshBase&& other) noexcept;
    InstanceMeshBase& operator=(InstanceMeshBase&& other) noexcept;

    ~InstanceMeshBase() override {
        for (auto& vbo: m_instanceVbos) {
            if (vbo != 0) glDeleteBuffers(1, &vbo);
        }
        m_instanceCount = 0;
    }

    virtual void drawInstance(BeforeDCCallback callback) const;
};

class ModelInstanceMesh : public InstanceMeshBase
{
public:
    using InstanceMeshBase::InstanceMeshBase;
    ModelInstanceMesh& operator=(ModelInstanceMesh&& other) noexcept {
        if (this != &other) InstanceMeshBase::operator=(std::move(other));
        return *this;
    }

    void setInstanceData(const vector<glm::mat4>& modelMatrixs);
};

class DebugArrowMesh : public InstanceMeshBase
{
public:
    using InstanceMeshBase::InstanceMeshBase;
    DebugArrowMesh& operator=(DebugArrowMesh&& other) noexcept {
        if (this != &other) InstanceMeshBase::operator=(std::move(other));
        return *this;
    }

    void setInstanceData(const vector<glm::mat4>& modelMatrixs, const vector<glm::vec3>& colors);
};


}  // namespace YAGE::Graphics
