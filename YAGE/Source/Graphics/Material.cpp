#include "Material.h"
#include "Utils/ResourceUtils.h"

namespace YAGE::Graphics {

using namespace std;

static const char* defaultVSPath  = ":/Assets/Shader/VertexShader/VS_Default.glsl";
static const char* defaultFSPath  = ":/Assets/Shader/FragmentShader/FS_Default.glsl";
static const char* defaultTexPath = ":/Assets/Images/Textures/default.jpg";

Material::Material()
    : m_shaderProgram(make_shared<ShaderProgram>(defaultVSPath, defaultFSPath, true)) { }

Material::Material(shared_ptr<ShaderProgram> shaderProgram)
    : m_shaderProgram(std::move(shaderProgram)) { }

void Material::use() {
    assert(m_shaderProgram && "Material's shader program can't be null.");
    m_shaderProgram->use();

    m_shaderProgram->setUniform("material.enableAlbedo", false);
    if (albedo) {
        albedo->activate(0);
        m_shaderProgram->setUniform("material.albedo", 0);
        m_shaderProgram->setUniform("material.enableAlbedo", true);
    }

    m_afterUsedEmitter.emit(*this);
}

BlinnPhongMaterial::BlinnPhongMaterial(): Material() { }

BlinnPhongMaterial::BlinnPhongMaterial(shared_ptr<ShaderProgram> shaderProgram)
    : Material(shaderProgram) { }

void BlinnPhongMaterial::use() {
    Material::use();
    auto& shaderProg = shaderProgram();

    shaderProg.setUniform("material.shininess", shininess);
    shaderProg.setUniform("material.enableSpecular", false);
    if (specular) {
        specular->activate(1);
        shaderProg.setUniform("material.specular", 1);  // 设置纹理采样器
        shaderProg.setUniform("material.enableSpecular", true);
    }

    shaderProg.setUniform("material.enableNormal", false);
    if (normal) {
        normal->activate(2);
        shaderProg.setUniform("material.normal", 2);  // 设置纹理采样器
        shaderProg.setUniform("material.enableNormal", true);
    }
}

/*====-------------- FrameBufferMaterial --------------====*/

const float exposure = 0.7f;

void FrameBufferMaterial::use() {
    m_shaderProgram->use();

    if (m_frameBuffer) {
        m_shaderProgram->setUniform("exposure", exposure); // 曝光度
        m_frameBuffer->activeColor(11, 0);
        m_shaderProgram->setUniform("sceneTexture", 11);
        m_frameBuffer->activeDepth(12);
        m_shaderProgram->setUniform("sceneDepthTexture", 12);
    } else {
        qWarning() << "FrameBufferMaterial: FrameBuffer is not set.";
    }

    m_afterUsedEmitter.emit(*this);
}

/*====-------------- MRTFrameBufferMaterial --------------====*/

void MRTFrameBufferMaterial::use() {
    m_shaderProgram->use();
    
    if (m_frameBuffer) {
        m_shaderProgram->setUniform("exposure", exposure); // 曝光度
        m_frameBuffer->activeColor(11, 0);
        m_shaderProgram->setUniform("sceneTexture", 11);
        m_frameBuffer->activeColor(12, 1);
        m_shaderProgram->setUniform("brightTexture", 12);
        m_frameBuffer->activeDepth(13);
        m_shaderProgram->setUniform("sceneDepthTexture", 13);
    } else {
        qWarning() << "MRTFrameBufferMaterial: FrameBuffer is not set.";
    }

    m_afterUsedEmitter.emit(*this);
}

/*====-------------- SkyboxMaterial --------------====*/

void SkyboxMaterial::use() {
    m_shaderProgram->use();

    if (m_skyboxTexture) {
        m_skyboxTexture->activate(0);
        m_shaderProgram->setUniform("cubeMap", 0);
    } else {
        qWarning() << "SkyboxMaterial: Skybox texture is not set.";
    }

    m_afterUsedEmitter.emit(*this);
}

}  // namespace YAGE::Graphics
