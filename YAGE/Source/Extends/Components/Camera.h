#pragma once
#include <memory>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <glm/glm.hpp>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/norm.hpp>
#include "Game/IComponent.h"
#include "Game/GameObject.h"
#include "Light.h"
#include "Graphics/Mesh.h"
#include "Graphics/FrameBuffer.h"
#include "Extends/Components/Light.h"

namespace YAGE::Extends::Components {
using nlohmann::json;
using std::shared_ptr;
using std::unique_ptr;
using std::type_index;
using std::unordered_map;
using std::vector;

class Camera : public Game::IComponent
{
public:

    /* 投影类型 */
    enum class ProjectionType {
        Perspective,
        Orthographic
    };

    /* 渲染前如何清除缓冲区 */
    enum class ClearFlags {
        Skybox,      // 清除并绘制天空盒
        SolidColor,  // 清除为纯色
        DepthOnly,   // 只清除深度缓冲区
        Nothing      // 不清除（用于相机叠加）
    };

private:
    /* 渲染控制 */
    ClearFlags m_clearFlags = ClearFlags::SolidColor;
    glm::vec4  m_backgroundColor{0.0f, 0.0f, 0.0f, 1.0f};
    int        m_depth       = -1;
    uint32_t   m_cullingMask = 0xFFFFFFFF;  // TODO == hxx 【剔除遮罩】，默认渲染所有层

    /* 投影参数 */
    ProjectionType m_projectionType = ProjectionType::Perspective;
    float          m_fieldOfView    = 60.0f;  // fov（投影矩阵）
    float          m_orthoSize      = 2.0f;   // 正交大小（正交矩阵）
    float          m_aspectRatio    = 16.0f / 9.0f;
    float          m_nearPlane      = 0.1f;
    float          m_farPlane       = 300.0f;

    /* 渲染目标 */
    shared_ptr<Graphics::FrameBufferBase> m_targetFramebuffer{};  // 渲染目标缓冲区

    /* 矩阵缓存 */
    mutable glm::mat4 m_persProjectionMatrix;
    mutable glm::mat4 m_orthProjectionMatrix;
    mutable bool      m_projectionMatrixDirty = true;  // 投影矩阵是否需要重新计算

    shared_ptr<Graphics::DebugArrowMesh> m_debugArrowMesh;

public:
    Camera(Game::GameObject* gameObject);

    std::pair<type_index, json> toJson() const override;

    void awake() override;

    bool isMainCamera() const;

    /*====-------------- Properties --------------====*/

    ClearFlags clearFlags() const {
        return m_clearFlags;
    }
    void clearFlags(ClearFlags flags) {
        m_clearFlags = flags;
    }
    const glm::vec4& backgroundColor() const {
        return m_backgroundColor;
    }
    void backgroundColor(const glm::vec4& color) {
        m_backgroundColor = color;
    }
    int depth() const {
        return m_depth;
    }
    void depth(int value);

    const shared_ptr<Graphics::FrameBufferBase>& targetFramebuffer() const {
        return m_targetFramebuffer;
    }
    void targetFramebuffer(shared_ptr<Graphics::FrameBufferBase> framebuffer) {
        m_targetFramebuffer = std::move(framebuffer);
        markDirty();
    }

    ProjectionType projectionType() const {
        return m_projectionType;
    }
    void projectionType(ProjectionType type) {
        m_projectionType = type;
        markDirty();
    }
    float fieldOfView() const {
        return m_fieldOfView;
    }
    void fieldOfView(float fov) {
        m_fieldOfView = fov;
        markDirty();
    }
    float orthoSize() const {
        return m_orthoSize;
    }
    void orthoSize(float size) {
        m_orthoSize = size;
        markDirty();
    }
    float aspectRatio() const {
        return m_aspectRatio;
    }
    void aspectRatio(float ratio) {
        m_aspectRatio = ratio;
        markDirty();
    }
    float nearPlane() const {
        return m_nearPlane;
    }
    void nearPlane(float nearPlane) {
        m_nearPlane = nearPlane;
        markDirty();
    }
    float farPlane() const {
        return m_farPlane;
    }
    void farPlane(float farPlane) {
        m_farPlane = farPlane;
        markDirty();
    }

    const glm::mat4& viewMatrix() const {
        return transform().worldToLocalMatrix();
    }
    const glm::mat4& projectionMatrix() const {
        if (m_projectionMatrixDirty) updateProjectionMatrix();
        return m_projectionType == ProjectionType::Perspective ? m_persProjectionMatrix : m_orthProjectionMatrix;
    }
    const glm::mat4& persProjectionMatrix() const {
        if (m_projectionMatrixDirty) updateProjectionMatrix();
        return m_persProjectionMatrix;
    }
    const glm::mat4& orthProjectionMatrix() const {
        if (m_projectionMatrixDirty) updateProjectionMatrix();
        return m_orthProjectionMatrix;
    }

protected:

    void markDirty() const {
        m_projectionMatrixDirty = true;
    }
    void updateProjectionMatrix() const;

    /*====-------------- Render --------------====*/
public:

    template<typename InputIt>
    void draw(InputIt first, InputIt last, const vector<Light*>& lights) const {
        if (m_targetFramebuffer) m_targetFramebuffer->bind();

        if (m_projectionMatrixDirty) updateProjectionMatrix();

        glEnable(GL_DEPTH_TEST);  // 启用深度测试

        // 源颜色直接使用 alpha，缓冲里的颜色用 1-alpha
        glEnable(GL_BLEND);  // 启用混合
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        // 当同时通过深度和模版测试时，将模版缓冲替换为 glStencilFunc 指定的参考值
        glEnable(GL_STENCIL_TEST);                     // 启用深度测试
        glStencilOp(GL_KEEP, GL_REPLACE, GL_REPLACE);  // 设置模板操作

        // 启用面剔除
        glEnable(GL_CULL_FACE);
        glCullFace(GL_BACK);  // 剔除背面
        glFrontFace(GL_CCW);  // 设置前面为逆时针（默认是顺时针）

        if (m_clearFlags == ClearFlags::SolidColor) {
            glClearColor(
                m_backgroundColor.r, m_backgroundColor.g, m_backgroundColor.b, m_backgroundColor.a
            );
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
        } else if (m_clearFlags == ClearFlags::DepthOnly) {
            glClear(GL_DEPTH_BUFFER_BIT);
        }

        bool mainCamera = isMainCamera();
        vector<Light*> emptyLights{};

        glStencilMask(0x00);  // 非描边物体不写入模版
        Game::Transform* trans = &transform();
        Game::GameObject*                                                    skyboxObject = nullptr;
        vector<Game::GameObject*>                                            outlineObjects;
        vector<Game::GameObject*>                                            translucentObjects;
        vector<Game::GameObject*>                                            debugObjects;
        unordered_map<shared_ptr<Graphics::Mesh>, vector<Game::GameObject*>> meshInstances;
        for (auto it = first; it != last; ++it) {
            if (!it->activeInHierarchy()) continue; /* 不渲染非激活物体 */
            
            /* 处理 render mask */
            if (it->hasRenderMask(Game::RenderMask::debug)) {
                debugObjects.push_back(&(*it));
            }

            /* 处理 render effect */
            if (it->renderEffect() == Game::RenderEffect::postProcessing) {
                if (mainCamera) it->draw(trans, projectionMatrix(), emptyLights);
                else continue;  // 仅主相机支持后处理
            } else if (mainCamera) {
                continue;  // 主相机不渲染场景
            } else if (it->renderEffect() == Game::RenderEffect::outline) {
                outlineObjects.push_back(&(*it));
            } else if (it->renderEffect() == Game::RenderEffect::skybox) {
                skyboxObject = &(*it);
            } else if (it->renderEffect() == Game::RenderEffect::modelInstance) {
                shared_ptr<Graphics::Mesh> instanceMesh = it->mesh();
                meshInstances[instanceMesh].push_back(&(*it));
            } else if (it->mesh() && it->mesh()->translucent()) {
                translucentObjects.push_back(&(*it));
            } else {
                it->draw(trans, projectionMatrix(), lights);
            }
        }

        /* 绘制批量实例（这里直接假设不透明） */
        for (const auto& [mesh, instances]: meshInstances) {
            if (!mesh) continue;              // 如果 mesh 为空，跳过
            if (instances.empty()) continue;  // 如果没有实例，跳过
            vector<glm::mat4> instanceMatrices;
            for (const auto& instance: instances) {
                instanceMatrices.push_back(instance->transform().localToWorldMatrix());
            }
            instances[0]->drawInstance(trans, projectionMatrix(), instanceMatrices, lights);
        }

        /* 描边物体，绘制时更新模版缓冲 */
        glStencilFunc(GL_ALWAYS, 1, 0xFF);  // 参考值为 1
        glStencilMask(0xFF);                // 描边物体写入模版
        for (Game::GameObject* gameObject: outlineObjects) {
            if (gameObject->mesh() && gameObject->mesh()->translucent()) {
                translucentObjects.push_back(gameObject);
            } else {
                gameObject->draw(trans, projectionMatrix(), lights);  // 这里物体会将模版缓冲对应部份写为 1
            }
        }
        glStencilMask(0x00);

        /* 渲染描边（有 Bug，先禁用了） */
        // glEnable(GL_STENCIL_TEST);
        // glStencilFunc(GL_EQUAL, 1, 0xFF);
        // glStencilMask(0x00);                  // 描边渲染不该写模版缓冲
        // glDisable(GL_DEPTH_TEST);             // 禁用深度测试
        // for (Game::GameObject* gameObject: outlineObjects) {
        //     gameObject->drawOutline(trans, projectionMatrix());  // 绘制描边
        // }
        // glStencilMask(0xFF);
        // glStencilFunc(GL_NOTEQUAL, 1, 0xFF);  // 不渲染等于 1 的部份（即，之前物体填入的区域）
        // glDisable(GL_STENCIL_TEST);
        // glEnable(GL_DEPTH_TEST);

        /* 排序透明物体，相对于相机的深度 */
        std::sort(
            translucentObjects.begin(), translucentObjects.end(),
            [this](Game::GameObject* a, Game::GameObject* b) {
            return glm::length2(a->transform().position() - transform().position()) >
                   glm::length2(b->transform().position() - transform().position());
        }
        );

        /* 最后渲染天空盒（但早于透明物体），充分利用提前深度测试 */
        if (skyboxObject) {
            glDepthFunc(GL_LEQUAL);
            skyboxObject->draw(trans, m_persProjectionMatrix, lights);
            glDepthFunc(GL_LESS);  // 恢复深度函数
        }

        /* 从远到近渲染透明物体 */
        for (Game::GameObject* gameObject: translucentObjects) {
            if (gameObject->renderEffect() == Game::RenderEffect::outline) glStencilMask(0xFF);
            else glStencilMask(0x00);        // 透明物体不写入模
            gameObject->draw(trans, projectionMatrix(), lights);  // 渲染透明物体
        }

        /* 绘制 debug objects */
        if (debugObjects.size() > 0)
            drawDebugArrows(debugObjects);

        if (m_targetFramebuffer) m_targetFramebuffer->unbind();  // 渲染完成后解绑帧缓冲
    }

private:

    void drawDebugArrows(const vector<Game::GameObject*>& gameObjects) const;
};

}  // namespace YAGE::Extends::Components
