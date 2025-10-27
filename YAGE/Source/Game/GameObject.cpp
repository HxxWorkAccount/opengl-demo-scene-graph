#include <cmath>
#include <stdexcept>
#include <algorithm>
#include "GameObject.h"
#include "glad/glad.h"
#include "Utils/CommonUtils.h"
#include "Manager/GameEngine.h"
#include "Extends/Materials/MiscMaterials.h"
#include "Extends/Components/Camera.h"
#include "Extends/Components/Light.h"

namespace YAGE::Game {
using std::vector;
using Game::IComponent;
using Extends::Components::Camera;
using Extends::Components::Light;

GameObject::GameObject(): m_transform(this) { }

GameObject::GameObject(shared_ptr<Graphics::Mesh> mesh): GameObject() {
    m_mesh = std::move(mesh);
}

GameObject::GameObject(GameObject&& other) noexcept
    : m_mesh(std::move(other.m_mesh)), m_transform(std::move(other.m_transform)) {
    m_transform.m_gameObject = this;
}

GameObject& GameObject::operator=(GameObject&& other) noexcept {
    m_mesh                    = std::move(other.m_mesh);
    m_transform               = std::move(other.m_transform);
    m_transform.m_gameObject = this;
    return *this;
}

/*====-------------- Scene --------------====*/

Scene* GameObject::scene() const {
    return Manager::GameEngine::instance().getScene(this);
}

vector<IComponent*> GameObject::selfDestroy() {
    vector<IComponent*> invalidComponents;
    selfDestroyImpl(invalidComponents);
    return invalidComponents;
}

void GameObject::selfDestroyImpl(vector<IComponent*>& invalidComponents) {
    Scene* scene = this->scene();
    assert(scene != nullptr && "GameObject must be part of a Scene before selfDestroy is called.");
    // 遍历组件，调用 onDestroy
    for (auto& component: m_components) {
        scene->_rawDestroyComponent(component.get());
        invalidComponents.push_back(component.get());
    }
    m_components.clear();
    m_componentMap.clear();
    for (Transform* child: m_transform.children()) {
        child->gameObject()->selfDestroyImpl(invalidComponents);
    }
}

void GameObject::destroy(GameObject* gameObject) {
    auto scene = Manager::GameEngine::instance().getScene(gameObject);
    scene->destroyGameObject(gameObject);
}

void GameObject::destroy(IComponent* component) {
    auto scene = Manager::GameEngine::instance().getScene(&component->gameObject());
    scene->destroyComponent(component);
}

GameObject* GameObject::instantiate(const std::string& name, shared_ptr<Graphics::Mesh> mesh) {
    return Manager::GameEngine::instance().currScene()->createGameObject(name, std::move(mesh));
}

/*====-------------- Component --------------====*/

IComponent* GameObject::getComponent(type_index type) const {
    auto it = m_componentMap.find(type);
    if (it != m_componentMap.end()) return m_components[it->second].get();
    return nullptr;
}

IComponent* GameObject::getComponent(size_t index) const {
    if (index < m_components.size()) return m_components[index].get();
    return nullptr;
}

void GameObject::removeComponent(IComponent* component) {
    scene()->destroyComponent(component);
}

bool GameObject::eraseComponent(IComponent* component) {
    if (!component) return false;
    type_index typeIdx = type_index(typeid(*component));
    return eraseComponent(typeIdx);
}

bool GameObject::eraseComponent(type_index typeIdx) {
    auto it = m_componentMap.find(typeIdx);
    if (it != m_componentMap.end()) {
        size_t index = it->second;
        std::swap(m_components[index], m_components.back());
        m_components.pop_back();
        m_componentMap.erase(it);
        if (index < m_components.size()) {  // 如果删除的不是最后一个元素，则要更新交换后的索引
            m_componentMap[type_index(typeid(m_components[index]))] = index;  // 更新索引
        }
        return true;
    }
    return false;
}

void GameObject::initComponent(IComponent* component) {
    scene()->_initComponent(component);
}

void GameObject::draw(const Transform* view, const glm::mat4& projection, const vector<Light*>& lights, bool reverseLook) const {
    if (!m_mesh) return;
    auto setTransformMatrix = [this, view, reverseLook, &projection, &lights](const Graphics::Material& material) {
        const auto& shaderProgram = material.shaderProgram();
        shaderProgram.setUniform("viewWorldPos", view->position());
        shaderProgram.setUniform("modelMatrix", m_transform.localToWorldMatrix());
        shaderProgram.setUniform("inverseModelMatrix", m_transform.worldToLocalMatrix());
        auto viewMatrix = view->viewMatrix(reverseLook);
        shaderProgram.setUniform("viewMatrix", viewMatrix);
        shaderProgram.setUniform("projectionMatrix", projection);

        GLenum lightNum = 10;
        for (const auto& light: lights) {
            if (light->enabled()) {
                light->setUniform(shaderProgram);
                light->buffer()->activeDepth(lightNum);
                shaderProgram.setUniform(light->uniformName() + "ShadowMap", (int)lightNum);
                lightNum++;
            }
        }
    };
    m_mesh->draw(setTransformMatrix);
}

void GameObject::drawOutline(const Transform* view, const glm::mat4& projection, bool reverseLook) const {
    if (!m_mesh) return;
    auto outlineMaterial = Extends::Materials::getOutlineMaterial();
    auto setTransformMatrix = [this, view, &projection, reverseLook](const Graphics::Material& material) {
        const auto& shaderProgram = material.shaderProgram();
        shaderProgram.setUniform("viewWorldPos", view->position());
        shaderProgram.setUniform("modelMatrix", m_transform.localToWorldMatrix());
        shaderProgram.setUniform("inverseModelMatrix", m_transform.worldToLocalMatrix());
        auto viewMatrix = view->viewMatrix(reverseLook);
        shaderProgram.setUniform("viewMatrix", viewMatrix);
        shaderProgram.setUniform("projectionMatrix", projection);
    };
    m_mesh->draw(outlineMaterial, setTransformMatrix);
}

void GameObject::drawInstance(const Transform* view, const glm::mat4& projection, const vector<glm::mat4>& modelMatrixs, const vector<Light*>& lights, bool reverseLook) const {
    if (!m_mesh) return;

    auto instanceMesh = std::dynamic_pointer_cast<Graphics::ModelInstanceMesh>(m_mesh);
    if (!instanceMesh) {
        qDebug() << "GameObject::drawInstance: Mesh is not a ModelInstanceMesh.";
        return;
    }

    auto setTransformMatrix = [this, view, &projection, reverseLook, &lights](const Graphics::Material& material) {
        const auto& shaderProgram = material.shaderProgram();
        shaderProgram.setUniform("viewWorldPos", view->position());
        auto viewMatrix = view->viewMatrix(reverseLook);
        shaderProgram.setUniform("viewMatrix", viewMatrix);
        shaderProgram.setUniform("projectionMatrix", projection);

        for (const auto& light: lights) {
            if (light->enabled()) {
                light->setUniform(shaderProgram);
            }
        }
    };

    instanceMesh->setInstanceData(modelMatrixs);
    instanceMesh->drawInstance(setTransformMatrix);
}

}  // namespace YAGE::Game
