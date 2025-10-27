#include "MiscMeshes.h"
#include "Extends/Materials/MiscMaterials.h"

namespace YAGE::Extends::Meshes {
using namespace std;
using Graphics::Material;
using Graphics::Mesh;
using Graphics::Vertex;

/* 创建立方体网格 */
shared_ptr<Mesh> createCube(shared_ptr<Material> material) {
    // 立方体的顶点数据（位置｜normal｜UV）
    vector<Vertex> vertices = {
        // 前面
        {{-0.5f, -0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},
        {{0.5f, -0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}},
        {{0.5f, 0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
        {{-0.5f, 0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},

        // 后面
        {{-0.5f, -0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {1.0f, 0.0f}},
        {{-0.5f, 0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {1.0f, 1.0f}},
        {{0.5f, 0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f}},
        {{0.5f, -0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 0.0f}},

        // 上面
        {{-0.5f, 0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}, {0.0f, 1.0f}},
        {{-0.5f, 0.5f, 0.5f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f}},
        {{0.5f, 0.5f, 0.5f}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f}},
        {{0.5f, 0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}, {1.0f, 1.0f}},

        // 下面
        {{-0.5f, -0.5f, -0.5f}, {0.0f, -1.0f, 0.0f}, {0.0f, 0.0f}},
        {{0.5f, -0.5f, -0.5f}, {0.0f, -1.0f, 0.0f}, {1.0f, 0.0f}},
        {{0.5f, -0.5f, 0.5f}, {0.0f, -1.0f, 0.0f}, {1.0f, 1.0f}},
        {{-0.5f, -0.5f, 0.5f}, {0.0f, -1.0f, 0.0f}, {0.0f, 1.0f}},

        // 右面
        {{0.5f, -0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{0.5f, 0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}},
        {{0.5f, 0.5f, 0.5f}, {1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}},
        {{0.5f, -0.5f, 0.5f}, {1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},

        // 左面
        {{-0.5f, -0.5f, -0.5f}, {-1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},
        {{-0.5f, -0.5f, 0.5f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{-0.5f, 0.5f, 0.5f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}},
        {{-0.5f, 0.5f, -0.5f}, {-1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}}};

    // 立方体的索引数据
    vector<unsigned int> indices = {
        0,  1,  2,  2,  3,  0,   // 前面
        4,  5,  6,  6,  7,  4,   // 后面
        8,  9,  10, 10, 11, 8,   // 上面
        12, 13, 14, 14, 15, 12,  // 下面
        16, 17, 18, 18, 19, 16,  // 右面
        20, 21, 22, 22, 23, 20   // 左面
    };

    Vertex::calculateTangentsAndBitangents(vertices, indices);

    return make_shared<Mesh>(std::move(vertices), std::move(indices), std::move(material));
}

shared_ptr<Mesh> createRectangularPrism(shared_ptr<Material> material) {
    // 长方体的顶点数据（位置｜normal｜UV）
    vector<Vertex> vertices = {
        // 前面
        {{-0.5f, -0.5f, 1.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},
        {{0.5f, -0.5f, 1.0f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}},
        {{0.5f, 0.5f, 1.0f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
        {{-0.5f, 0.5f, 1.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},

        // 后面
        {{-0.5f, -0.5f, -1.0f}, {0.0f, 0.0f, -1.0f}, {1.0f, 0.0f}},
        {{-0.5f, 0.5f, -1.0f}, {0.0f, 0.0f, -1.0f}, {1.0f, 1.0f}},
        {{0.5f, 0.5f, -1.0f}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f}},
        {{0.5f, -0.5f, -1.0f}, {0.0f, 0.0f, -1.0f}, {0.0f, 0.0f}},

        // 上面
        {{-0.5f, 0.5f, -1.0f}, {0.0f, 1.0f, 0.0f}, {0.0f, 1.0f}},
        {{-0.5f, 0.5f, 1.0f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f}},
        {{0.5f, 0.5f, 1.0f}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f}},
        {{0.5f, 0.5f, -1.0f}, {0.0f, 1.0f, 0.0f}, {1.0f, 1.0f}},

        // 下面
        {{-0.5f, -0.5f, -1.0f}, {0.0f, -1.0f, 0.0f}, {0.0f, 0.0f}},
        {{0.5f, -0.5f, -1.0f}, {0.0f, -1.0f, 0.0f}, {1.0f, 0.0f}},
        {{0.5f, -0.5f, 1.0f}, {0.0f, -1.0f, 0.0f}, {1.0f, 1.0f}},
        {{-0.5f, -0.5f, 1.0f}, {0.0f, -1.0f, 0.0f}, {0.0f, 1.0f}},

        // 右面
        {{0.5f, -0.5f, -1.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{0.5f, 0.5f, -1.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}},
        {{0.5f, 0.5f, 1.0f}, {1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}},
        {{0.5f, -0.5f, 1.0f}, {1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},

        // 左面
        {{-0.5f, -0.5f, -1.0f}, {-1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},
        {{-0.5f, -0.5f, 1.0f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{-0.5f, 0.5f, 1.0f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}},
        {{-0.5f, 0.5f, -1.0f}, {-1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}}};

    // 索引数据
    vector<unsigned int> indices = {
        0,  1,  2,  2,  3,  0,   // 前面
        4,  5,  6,  6,  7,  4,   // 后面
        8,  9,  10, 10, 11, 8,   // 上面
        12, 13, 14, 14, 15, 12,  // 下面
        16, 17, 18, 18, 19, 16,  // 右面
        20, 21, 22, 22, 23, 20   // 左面
    };

    Vertex::calculateTangentsAndBitangents(vertices, indices);

    return make_shared<Mesh>(std::move(vertices), std::move(indices), std::move(material));
}

shared_ptr<Mesh> createTriangle(shared_ptr<Material> material) {
    vector<Vertex> vertices = {
        // 左下
        {{-0.5f, -0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},
        // 右下
        {{0.5f, -0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}},
        // 顶部
        {{0.0f, 0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.5f, 1.0f}},
    };
    vector<unsigned int> indices = {};
    Vertex::calculateTangentsAndBitangents(vertices, indices);
    return make_shared<Mesh>(std::move(vertices), std::move(indices), std::move(material));
}

shared_ptr<Mesh> createRectangle(shared_ptr<Material> material) {
    vector<Vertex> vertices = {
        // 左上
        {{-0.5f, 0.5f, 0.0f}, {1.0f, 1.0f, 0.0f}, {0.0f, 1.0f}},
        // 左下
        {{-0.5f, -0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},
        // 右下
        {{0.5f, -0.5f, 0.0f}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f}},
        // 右上
        {{0.5f, 0.5f, 0.0f}, {1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}}};
    vector<unsigned int> indices = {
        // 注意逆时针
        0, 1, 2,  // 第一个三角形
        2, 3, 0   // 第二个三角形
    };
    Vertex::calculateTangentsAndBitangents(vertices, indices);
    return make_shared<Mesh>(std::move(vertices), std::move(indices), std::move(material));
}

/* 创建朝上的平面 */
shared_ptr<Mesh> createPlane(float size, shared_ptr<Material> material) {
    // 平面的顶点数据（XZ平面）
    vector<Vertex> vertices = {
        {{-size, 0.0f, -size}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f}},
        {{size, 0.0f, -size}, {0.0f, 1.0f, 0.0f}, {10.0f, 0.0f}},
        {{size, 0.0f, size}, {0.0f, 1.0f, 0.0f}, {10.0f, 10.0f}},
        {{-size, 0.0f, size}, {0.0f, 1.0f, 0.0f}, {0.0f, 10.0f}}};

    // 平面的索引数据（逆时针）
    vector<unsigned int> indices = {
        0, 2, 1,  // 第一个三角形
        2, 0, 3   // 第二个三角形
    };

    Vertex::calculateTangentsAndBitangents(vertices, indices);
    return make_shared<Mesh>(std::move(vertices), std::move(indices), std::move(material));
}

/* 创建四边形网格，垂直地面 */
shared_ptr<Mesh> createQuad(shared_ptr<Material> material) {
    vector<Vertex> vertices = {
        // 左上
        {{-0.5f, 0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},
        // 左下
        {{-0.5f, -0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},
        // 右下
        {{0.5f, -0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}},
        // 右上
        {{0.5f, 0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}}};
    vector<unsigned int> indices = {0, 1, 2, 2, 3, 0};
    Vertex::calculateTangentsAndBitangents(vertices, indices);
    return make_shared<Mesh>(std::move(vertices), std::move(indices), std::move(material));
}

/* 创建球体模型 */
shared_ptr<Mesh> createSphere(shared_ptr<Material> material, int segments) {
    segments = max(segments, 3);  // 确保 segments 至少为 3

    vector<Vertex>       vertices;
    vector<unsigned int> indices;

    const float radius = 0.5f;  // 半径
    const float PI     = glm::pi<float>();

    // 生成球的顶点
    for (int y = 0; y <= segments; ++y) {
        for (int x = 0; x <= segments; ++x) {
            float xSegment = (float)x / (float)segments;
            float ySegment = (float)y / (float)segments;
            float xPos     = cos(xSegment * 2.0f * PI) * sin(ySegment * PI) * radius;
            float yPos     = cos(ySegment * PI) * radius;
            float zPos     = sin(xSegment * 2.0f * PI) * sin(ySegment * PI) * radius;

            Vertex vertex;
            // 位置
            vertex.position[0] = xPos;
            vertex.position[1] = yPos;
            vertex.position[2] = zPos;

            // 法线（归一化的位置，因为是球体）
            vertex.normal[0] = xPos / radius;
            vertex.normal[1] = yPos / radius;
            vertex.normal[2] = zPos / radius;

            // 纹理坐标
            vertex.texCoord[0] = xSegment;
            vertex.texCoord[1] = ySegment;

            vertices.push_back(vertex);
        }
    }

    // 生成球的索引
    for (int y = 0; y < segments; ++y) {
        for (int x = 0; x < segments; ++x) {
            indices.push_back((y + 1) * (segments + 1) + x);
            indices.push_back(y * (segments + 1) + x);
            indices.push_back(y * (segments + 1) + x + 1);

            indices.push_back((y + 1) * (segments + 1) + x);
            indices.push_back(y * (segments + 1) + x + 1);
            indices.push_back((y + 1) * (segments + 1) + x + 1);
        }
    }

    Vertex::calculateTangentsAndBitangents(vertices, indices);
    return make_shared<Mesh>(std::move(vertices), std::move(indices), std::move(material));
}

shared_ptr<Mesh> createSkybox(shared_ptr<Graphics::SkyboxMaterial> material) {
    if (!material) throw std::runtime_error("Skybox mesh requires a valid SkyboxMaterial");

    // 立方体的顶点数据（位置），normal 和 UV 是不需要的，这里写了只是为了能跑
    vector<Vertex> vertices = {
        {{-1.0f, 1.0f, -1.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{-1.0f, -1.0f, -1.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{1.0f, -1.0f, -1.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{1.0f, -1.0f, -1.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{1.0f, 1.0f, -1.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{-1.0f, 1.0f, -1.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},

        {{-1.0f, -1.0f, 1.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{-1.0f, -1.0f, -1.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{-1.0f, 1.0f, -1.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{-1.0f, 1.0f, -1.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{-1.0f, 1.0f, 1.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{-1.0f, -1.0f, 1.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},

        {{1.0f, -1.0f, -1.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{1.0f, -1.0f, 1.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{1.0f, 1.0f, 1.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{1.0f, 1.0f, 1.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{1.0f, 1.0f, -1.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{1.0f, -1.0f, -1.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},

        {{-1.0f, -1.0f, 1.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{-1.0f, 1.0f, 1.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{1.0f, 1.0f, 1.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{1.0f, 1.0f, 1.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{1.0f, -1.0f, 1.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{-1.0f, -1.0f, 1.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},

        {{-1.0f, 1.0f, -1.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{1.0f, 1.0f, -1.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{1.0f, 1.0f, 1.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{1.0f, 1.0f, 1.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{-1.0f, 1.0f, 1.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{-1.0f, 1.0f, -1.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},

        {{-1.0f, -1.0f, -1.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{-1.0f, -1.0f, 1.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{1.0f, -1.0f, -1.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{1.0f, -1.0f, -1.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{-1.0f, -1.0f, 1.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{1.0f, -1.0f, 1.0}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}}};
    vector<unsigned int> indices = {};  // 不需要 indices
    Vertex::calculateTangentsAndBitangents(vertices, indices);
    return make_shared<Mesh>(std::move(vertices), std::move(indices), std::move(material));
}

shared_ptr<ModelInstanceMesh> createInstanceCube(shared_ptr<Material> material) {
    // 立方体的顶点数据（位置｜normal｜UV）
    vector<Vertex> vertices = {
        // 前面
        {{-0.5f, -0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},
        {{0.5f, -0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}},
        {{0.5f, 0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
        {{-0.5f, 0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},

        // 后面
        {{-0.5f, -0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {1.0f, 0.0f}},
        {{-0.5f, 0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {1.0f, 1.0f}},
        {{0.5f, 0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f}},
        {{0.5f, -0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 0.0f}},

        // 上面
        {{-0.5f, 0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}, {0.0f, 1.0f}},
        {{-0.5f, 0.5f, 0.5f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f}},
        {{0.5f, 0.5f, 0.5f}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f}},
        {{0.5f, 0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}, {1.0f, 1.0f}},

        // 下面
        {{-0.5f, -0.5f, -0.5f}, {0.0f, -1.0f, 0.0f}, {0.0f, 0.0f}},
        {{0.5f, -0.5f, -0.5f}, {0.0f, -1.0f, 0.0f}, {1.0f, 0.0f}},
        {{0.5f, -0.5f, 0.5f}, {0.0f, -1.0f, 0.0f}, {1.0f, 1.0f}},
        {{-0.5f, -0.5f, 0.5f}, {0.0f, -1.0f, 0.0f}, {0.0f, 1.0f}},

        // 右面
        {{0.5f, -0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{0.5f, 0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}},
        {{0.5f, 0.5f, 0.5f}, {1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}},
        {{0.5f, -0.5f, 0.5f}, {1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},

        // 左面
        {{-0.5f, -0.5f, -0.5f}, {-1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},
        {{-0.5f, -0.5f, 0.5f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{-0.5f, 0.5f, 0.5f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}},
        {{-0.5f, 0.5f, -0.5f}, {-1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}}};

    // 立方体的索引数据
    vector<unsigned int> indices = {
        0,  1,  2,  2,  3,  0,   // 前面
        4,  5,  6,  6,  7,  4,   // 后面
        8,  9,  10, 10, 11, 8,   // 上面
        12, 13, 14, 14, 15, 12,  // 下面
        16, 17, 18, 18, 19, 16,  // 右面
        20, 21, 22, 22, 23, 20   // 左面
    };

    Vertex::calculateTangentsAndBitangents(vertices, indices);
    return make_shared<ModelInstanceMesh>(
        std::move(vertices), std::move(indices), std::move(material)
    );
}

shared_ptr<DebugArrowMesh> createDebugArrow() {
    // 一根极细的 quad
    vector<Vertex> vertices = {
        {{0.0f, 0.0f, 0.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{0.001f, 0.0f, 0.0f}, {1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},
        {{0.001f, 0.0f, 0.1f}, {1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}},
        {{0.0f, 0.0f, 0.1f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}},
    };
    vector<unsigned int> indices = {0, 1, 2, 2, 3, 0};  // 线段的索引
    auto material = Materials::createDebugArrowMaterial();
    return make_shared<DebugArrowMesh>(
        std::move(vertices), std::move(indices), std::move(material)
    );
}


}  // namespace YAGE::Extends::Meshes
