#include <QDebug>
#include "Light.h"
#include "Game/Scene.h"
#include <fmt/core.h>
#include "Extends/Materials/MiscMaterials.h"

namespace YAGE::Extends::Components {
using std::string;

Light::Light(Game::GameObject* gameObject, string uniformName)
    : IComponent(gameObject), m_uniformName(std::move(uniformName)) {
    m_projectionMatrix = glm::ortho(-4.0f, 4.0f, -4.0f, 4.0f, 0.1f, 150.0f);
    m_buffer = std::make_shared<Graphics::FrameBuffer>(Graphics::FrameBufferSpec{1024, 1024});
    m_bufferMaterial = Materials::createFrameBufferMaterial(m_buffer);
}

std::pair<type_index, json> Light::toJson() const {
    auto pair                  = Game::IComponent::toJson();
    pair.second["uniformName"] = m_uniformName;
    pair.second["ambient"] = fmt::format("{:.2f} {:.2f} {:.2f}", ambient.x, ambient.y, ambient.z);
    pair.second["diffuse"] = fmt::format("{:.2f} {:.2f} {:.2f}", diffuse.x, diffuse.y, diffuse.z);
    pair.second["specular"] = fmt::format("{:.2f} {:.2f} {:.2f}", specular.x, specular.y, specular.z);
    return pair;
}

void Light::awake() {
    auto scene = gameObject().scene();
    scene->_addLight(this);
}

void Light::onDestroy() {
    auto scene = gameObject().scene();
    scene->_removeLight(this);
}

void Light::setUniform(const Graphics::ShaderProgram& shaderProgram) const {
    shaderProgram.setUniform(uniformName() + ".ambient", ambient);
    shaderProgram.setUniform(uniformName() + ".diffuse", diffuse);
    shaderProgram.setUniform(uniformName() + ".specular", specular);
    shaderProgram.setUniform(uniformName() + ".viewMatrix", transform().viewMatrix(true));
    shaderProgram.setUniform(uniformName() + ".projectionMatrix", m_projectionMatrix);
}

void ParallelLight::setUniform(const Graphics::ShaderProgram& shaderProgram) const {
    Light::setUniform(shaderProgram);

    shaderProgram.setUniform(uniformName() + ".direction", transform().forward());
    shaderProgram.setUniform(uniformName() + ".viewMatrix", transform().viewMatrix(true));
    shaderProgram.setUniform(uniformName() + ".projectionMatrix", m_projectionMatrix);
}

void PointLight::setUniform(const Graphics::ShaderProgram& shaderProgram) const {
    Light::setUniform(shaderProgram);
    shaderProgram.setUniform(uniformName() + ".position", transform().position());
    shaderProgram.setUniform(uniformName() + ".constant", constant);
    shaderProgram.setUniform(uniformName() + ".linear", linear);
    shaderProgram.setUniform(uniformName() + ".quadratic", quadratic);
    shaderProgram.setUniform(uniformName() + ".viewMatrix", transform().viewMatrix(true));
    shaderProgram.setUniform(uniformName() + ".projectionMatrix", m_projectionMatrix);
}

void SpotLight::setUniform(const Graphics::ShaderProgram& shaderProgram) const {
    Light::setUniform(shaderProgram);
    shaderProgram.setUniform(uniformName() + ".position", transform().position());
    shaderProgram.setUniform(uniformName() + ".direction", transform().forward());
    shaderProgram.setUniform(uniformName() + ".constant", constant);
    shaderProgram.setUniform(uniformName() + ".linear", linear);
    shaderProgram.setUniform(uniformName() + ".quadratic", quadratic);
    shaderProgram.setUniform(uniformName() + ".innerCutOff", glm::cos(glm::radians(m_innerCutOff)));
    shaderProgram.setUniform(uniformName() + ".outerCutOff", glm::cos(glm::radians(m_outerCutOff)));
    shaderProgram.setUniform(uniformName() + ".viewMatrix", transform().viewMatrix(true));
    shaderProgram.setUniform(uniformName() + ".projectionMatrix", m_projectionMatrix);
}

}  // namespace YAGE::Extends::Components
