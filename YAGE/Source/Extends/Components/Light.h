#pragma once
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
#include <glm/glm.hpp>
#include "Game/IComponent.h"
#include "Game/GameObject.h"
#include "Graphics/Shader.h"
#include "Graphics/Material.h"
#include "Graphics/FrameBuffer.h"

namespace YAGE::Extends::Components {
using nlohmann::json;
using std::shared_ptr;
using std::string;
using std::type_index;
using std::unordered_map;
using std::vector;

class Light : public Game::IComponent
{
protected:
    string                                    m_uniformName;
    glm::mat4                                 m_projectionMatrix;
    shared_ptr<Graphics::FrameBuffer>         m_buffer;
    shared_ptr<Graphics::FrameBufferMaterial> m_bufferMaterial;

public:
    glm::vec3 ambient  = glm::vec3(0.1f);
    glm::vec3 diffuse  = glm::vec3(0.5f);
    glm::vec3 specular = glm::vec3(1.0f);

    Light(Game::GameObject* gameObject, string uniformName);

    const string& uniformName() const {
        return m_uniformName;
    }

    virtual const glm::mat4& projectionMatrix() const {
        return m_projectionMatrix;
    }
    const shared_ptr<Graphics::FrameBuffer>& buffer() const {
        return m_buffer;
    }
    const shared_ptr<Graphics::FrameBufferMaterial>& bufferMaterial() const {
        return m_bufferMaterial;
    }

    std::pair<type_index, json> toJson() const override;

    void awake() override;
    void onDestroy() override;

    virtual void setUniform(const Graphics::ShaderProgram& shaderProgram) const;

    template<typename InputIt>
    void drawDepthMap(InputIt first, InputIt last) {
        // 相机渲染，目标是渲染深度贴图，颜色无所谓
        m_buffer->bind();

        glEnable(GL_DEPTH_TEST);
        glDisable(GL_STENCIL_TEST);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

        // 剔除正面，消除自阴影瑕疵（还是不用了，会剔除 quad）
        glDisable(GL_CULL_FACE);
        // glEnable(GL_CULL_FACE);
        // glCullFace(GL_FRONT);

        Game::Transform*                                                     trans = &transform();
        vector<Light*>                                                       emptyLights;
        unordered_map<shared_ptr<Graphics::Mesh>, vector<Game::GameObject*>> meshInstances;
        for (auto it = first; it != last; ++it) {
            if (!it->activeInHierarchy()) continue; /* 不渲染非激活物体 */
            else if (it->hasRenderMask(Game::RenderMask::light)) {
                continue;
            } else if (it->renderEffect() == Game::RenderEffect::postProcessing) {
                continue;  // 不绘制后处理贴图
            } else if (it->renderEffect() == Game::RenderEffect::skybox) {
                continue;  // 不绘制天空盒
            } else if (it->renderEffect() == Game::RenderEffect::modelInstance) {
                shared_ptr<Graphics::Mesh> instanceMesh = it->mesh();
                meshInstances[instanceMesh].push_back(&(*it));
            } else {  // 其他物体统一当作不透明物体渲染
                it->draw(trans, projectionMatrix(), emptyLights, true);
            }
        }

        /* 绘制批量实例 */
        for (const auto& [mesh, instances]: meshInstances) {
            if (!mesh) continue;              // 如果 mesh 为空，跳过
            if (instances.empty()) continue;  // 如果没有实例，跳过
            vector<glm::mat4> instanceMatrices;
            for (const auto& instance: instances) {
                instanceMatrices.push_back(instance->transform().localToWorldMatrix());
            }
            instances[0]
                ->drawInstance(trans, projectionMatrix(), instanceMatrices, emptyLights, true);
        }

        m_buffer->unbind();
    }
};

class ParallelLight : public Light
{
    // 平行光的方向可以从 transform 获取

public:
    using Light::Light;

    void setUniform(const Graphics::ShaderProgram& shaderProgram) const override;
};

class PointLight : public Light
{
public:
    float constant  = 1.0f;     // 常数衰减
    float linear    = 0.027f;   // 线性衰减
    float quadratic = 0.0028f;  // 二次衰减

    using Light::Light;

    void setUniform(const Graphics::ShaderProgram& shaderProgram) const override;
};

class SpotLight : public Light
{
public:
    float constant  = 1.0f;     // 常数衰减
    float linear    = 0.007f;   // 线性衰减
    float quadratic = 0.0002f;  // 二次衰减

private:
    float m_innerCutOff = 12.5f;  // 内聚光角度，该角度以内不会（因为角度）衰减
    float m_outerCutOff = 17.5f;  // 外聚光角度，inner 到 outer 之间会因为角度衰减。确保 outer >= inner

public:
    SpotLight(Game::GameObject* gameObject, string uniformName)
        : Light(gameObject, std::move(uniformName)) {
        setCutOff(12.5f, 17.5f);
    }

    void setCutOff(float inner, float outer) {
        m_innerCutOff      = inner;
        m_outerCutOff      = outer;
        m_projectionMatrix = glm::perspective(
            glm::radians(m_outerCutOff),  // 视野角度
            1.0f,                         // 宽高比，假设正方形
            0.1f,                         // 近裁剪面
            150.0f                        // 远裁剪面
        );
    }

    void setUniform(const Graphics::ShaderProgram& shaderProgram) const override;
};

}  // namespace YAGE::Extends::Components
