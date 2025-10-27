#pragma once
#include <string>
#include <memory>
#include <functional>
#include "Shader.h"
#include "Texture.h"
#include "Utils/EventEmitter.h"
#include "Graphics/FrameBuffer.h"

namespace YAGE::Graphics {
using std::shared_ptr;
using std::string;
using std::unique_ptr;

class Material
{
    using AfterUsedEmitter = Utils::EventEmitter<const Material&>;

public:
    static inline const shared_ptr<Material> defaultMaterial() {
        /* 注意默认材质的贴图、shader 程序仍可能被修改，这里就防君子不防小人了 */
        static shared_ptr<Material> material{};
        if (!material) {
            material = std::make_shared<Material>();
        }
        return material;
    }

    using AfterUsedCallback = AfterUsedEmitter::CallbackType;

protected:

    AfterUsedEmitter          m_afterUsedEmitter;
    shared_ptr<ShaderProgram> m_shaderProgram;  // 着色器程序，不能为空

public:
    shared_ptr<Texture2D> albedo{};

    Material();  // 使用默认 shader，依然能用（考虑加个乱码格式的默认材质）
    Material(shared_ptr<ShaderProgram> shaderProgram);
    ~Material()                                    = default;
    Material(Material&& other) noexcept            = default;
    Material& operator=(Material&& other) noexcept = default;
    Material(const Material&)                      = delete;
    Material& operator=(const Material&)           = delete;

    shared_ptr<ShaderProgram> shaderProgramPtr() const {
        return m_shaderProgram;
    }
    const ShaderProgram& shaderProgram() const {
        return *m_shaderProgram;  // Material 的语义保证了指针不为空
    }

    /* 传入 nullptr 取消监听 */
    void onAfterUsed(AfterUsedCallback callback) {
        m_afterUsedEmitter.on(std::move(callback));
    }

    /* use 不是 const 的，因为 m_afterUsedEmitter 可能发生变化 */
    virtual void use();
};

class BlinnPhongMaterial : public Material
{
public:
    float                 shininess = 32;
    shared_ptr<Texture2D> specular;
    shared_ptr<Texture2D> normal;

    BlinnPhongMaterial();
    BlinnPhongMaterial(shared_ptr<ShaderProgram> shaderProgram);

private:
    void use() override;
};

class FrameBufferMaterial : public Material
{
    shared_ptr<Graphics::FrameBuffer> m_frameBuffer;

public:
    FrameBufferMaterial(
        shared_ptr<ShaderProgram>         shaderProgram,
        shared_ptr<Graphics::FrameBuffer> frameBuffer
    )
        : Material(std::move(shaderProgram)), m_frameBuffer(std::move(frameBuffer)) { }

    void use() override;
};

class MRTFrameBufferMaterial : public Material
{
    shared_ptr<Graphics::MRTFrameBuffer> m_frameBuffer;

public:
    MRTFrameBufferMaterial(
        shared_ptr<ShaderProgram>         shaderProgram,
        shared_ptr<Graphics::MRTFrameBuffer> frameBuffer
    )
        : Material(std::move(shaderProgram)), m_frameBuffer(std::move(frameBuffer)) { }

    void use() override;
};

class SkyboxMaterial : public Material
{
    shared_ptr<TextureCube> m_skyboxTexture;

public:
    SkyboxMaterial(shared_ptr<TextureCube> skyboxTexture, shared_ptr<ShaderProgram> shaderProgram)
        : Material(std::move(shaderProgram)), m_skyboxTexture(std::move(skyboxTexture)) {
        if (!m_skyboxTexture)
            throw std::runtime_error("SkyboxMaterial: skybox texture cannot be null");
    }

    void use() override;
};

}  // namespace YAGE::Graphics
