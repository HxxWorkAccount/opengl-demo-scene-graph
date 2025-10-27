#include <vector>
#include "Camera.h"
#include "Game/Scene.h"
#include "glad/glad.h"
#include "Extends/Meshes/MiscMeshes.h"
#include "Utils/MathUtils.h"

namespace YAGE::Extends::Components {
using namespace std;

Camera::Camera(Game::GameObject* gameObject): IComponent(gameObject) {
    m_debugArrowMesh = Extends::Meshes::createDebugArrow();
}

std::pair<type_index, json> Camera::toJson() const {
    auto pair                      = Game::IComponent::toJson();
    pair.second["backgroundColor"] = fmt::format(
        "{{{:.2f}, {:.2f}, {:.2f}, {:.2f}}}", m_backgroundColor.r, m_backgroundColor.g,
        m_backgroundColor.b, m_backgroundColor.a
    );
    pair.second["depth"]        = m_depth;
    pair.second["fov"]          = m_fieldOfView;
    pair.second["ortho size"]   = m_orthoSize;
    pair.second["aspect ratio"] = m_aspectRatio;
    pair.second["near plane"]   = m_nearPlane;
    pair.second["far plane"]    = m_farPlane;
    return pair;
}

void Camera::awake() {
    gameObject().scene()->_addCamera(this);
}

bool Camera::isMainCamera() const {
    return gameObject().scene()->mainCamera() == this;
}

void Camera::depth(int value) {
    m_depth = value;
    gameObject().scene()->_depthChanged();
}

void Camera::updateProjectionMatrix() const {
    const auto& trans = transform();

    m_persProjectionMatrix =
        glm::perspective(glm::radians(m_fieldOfView), m_aspectRatio, m_nearPlane, m_farPlane);
    m_orthProjectionMatrix = glm::ortho(
        -m_orthoSize * m_aspectRatio, m_orthoSize * m_aspectRatio, -m_orthoSize, m_orthoSize,
        m_nearPlane, m_farPlane
    );

    m_projectionMatrixDirty = false;
}

void Camera::drawDebugArrows(const vector<Game::GameObject*>& gameObjects) const {
    vector<glm::mat4> instanceMatrices;
    vector<glm::vec3> colors;

    for (Game::GameObject* gameObject: gameObjects) {
        if (!gameObject->mesh()) continue;
        const auto& mesh     = gameObject->mesh();
        const auto& vertices = mesh->vertices();
        // glm::vec3   pos      = gameObject->transform().position();
        glm::mat4 ltw = gameObject->transform().localToWorldMatrix();
        glm::mat3 ltwNoTranslation = glm::mat3(ltw); // 去掉平移部分
        for (const Graphics::Vertex& vertex: vertices) {
            // if ((vertex.normal.y >= 1.0f || vertex.normal.y <= -1.0f)) continue; // 只绘制特定面
            glm::vec3 pos = glm::vec3(ltw * glm::vec4(vertex.position, 1.0f));
            instanceMatrices.push_back(Utils::createLocalToWorld(pos, ltwNoTranslation * vertex.tangent));
            colors.push_back(glm::vec3(1.0f, 0.0f, 0.0f));  // 红色切线
            instanceMatrices.push_back(Utils::createLocalToWorld(pos, ltwNoTranslation * vertex.bitangent));
            colors.push_back(glm::vec3(0.0f, 1.0f, 0.0f));  // 绿色副切线
        }
    }

    auto setTransformMatrix = [this, &instanceMatrices, &colors](const Graphics::Material& material) {
        const auto& shaderProgram = material.shaderProgram();
        shaderProgram.setUniform("viewMatrix", transform().viewMatrix());
        shaderProgram.setUniform("projectionMatrix", projectionMatrix());
    };

    // qDebug() << "draw instance arrows:" << "instance count:" << instanceMatrices.size();

    glEnable(GL_DEPTH_TEST);
    // glDisable(GL_DEPTH_TEST); // 有时关掉看的清楚一点
    glDisable(GL_STENCIL_TEST);
    glDisable(GL_CULL_FACE);
    m_debugArrowMesh->setInstanceData(instanceMatrices, colors);
    m_debugArrowMesh->drawInstance(setTransformMatrix);
}

}  // namespace YAGE::Extends::Components
