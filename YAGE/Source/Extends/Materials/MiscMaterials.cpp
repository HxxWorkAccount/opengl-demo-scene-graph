#include "MiscMaterials.h"

namespace YAGE::Extends::Materials {
using namespace std;

shared_ptr<Graphics::Material> createTexturePractice() {
    static const char* vsPath = ":/Assets/Shader/VertexShader/VS_TexturePractice.glsl";
    static const char* fsPath = ":/Assets/Shader/FragmentShader/FS_TexturePractice.glsl";

    auto shaderProgram = make_shared<Graphics::ShaderProgram>(vsPath, fsPath, true);

    auto material    = make_shared<Graphics::Material>(std::move(shaderProgram));
    material->albedo = Utils::loadTextureFromQrc(
        ":/Assets/Images/Textures/container.jpg", Graphics::TextureWrapMode::Repeat,
        Graphics::TextureFilterMode::LinearMipmapLinear, Graphics::TextureFilterMode::Nearest
    );
    auto texture2 = Utils::loadTextureFromQrc(
        ":/Assets/Images/Textures/awesomeface.png", Graphics::TextureWrapMode::Repeat,
        Graphics::TextureFilterMode::LinearMipmapLinear, Graphics::TextureFilterMode::Linear
    );
    material->onAfterUsed([texture2](const Graphics::Material& material) {
        texture2->activate(1);                               // 激活纹理单元 1
        material.shaderProgram().setUniform("texture2", 1);  // 设置纹理采样器
        return false;
    });

    return material;
}

shared_ptr<Graphics::Material> createPlayground() {
    static const char* vsPath = ":/Assets/Shader/VertexShader/VS_Playground.glsl";
    static const char* fsPath = ":/Assets/Shader/FragmentShader/FS_Playground.glsl";

    auto shaderProgram = make_shared<Graphics::ShaderProgram>(vsPath, fsPath, true);

    auto material    = make_shared<Graphics::Material>(std::move(shaderProgram));
    material->albedo = Utils::loadTextureFromQrc(
        ":/Assets/Images/Textures/container.jpg", Graphics::TextureWrapMode::Repeat,
        Graphics::TextureFilterMode::LinearMipmapLinear, Graphics::TextureFilterMode::Nearest
    );
    auto texture2 = Utils::loadTextureFromQrc(
        ":/Assets/Images/Textures/awesomeface.png", Graphics::TextureWrapMode::Repeat,
        Graphics::TextureFilterMode::LinearMipmapLinear, Graphics::TextureFilterMode::Linear
    );
    material->onAfterUsed([texture2](const Graphics::Material& material) {
        texture2->activate(1);                               // 激活纹理单元 1
        material.shaderProgram().setUniform("texture2", 1);  // 设置纹理采样器
        return false;
    });

    return material;
}

shared_ptr<Graphics::BlinnPhongMaterial> createCheckboard() {
    // static const char* vsPath        = ":/Assets/Shader/VertexShader/VS_Default_BlinnPhong.glsl";
    // static const char* fsPath        = ":/Assets/Shader/FragmentShader/FS_Default_BlinnPhong.glsl";
    static const char* vsPath        = ":/Assets/Shader/VertexShader/VS_TestLight_Target.glsl";
    static const char* fsPath        = ":/Assets/Shader/FragmentShader/FS_TestLight_Target.glsl";
    auto               shaderProgram = make_shared<Graphics::ShaderProgram>(vsPath, fsPath, true);
    auto material    = make_shared<Graphics::BlinnPhongMaterial>(std::move(shaderProgram));
    material->albedo = Utils::loadTextureFromQrc(
        ":/Assets/Images/Textures/checkboard.png", Graphics::TextureWrapMode::Repeat,
        Graphics::TextureFilterMode::LinearMipmapLinear, Graphics::TextureFilterMode::Nearest
    );
    material->shininess = 10.0f;
    return material;
}

shared_ptr<Graphics::BlinnPhongMaterial> createBrick() {
    static const char* vsPath        = ":/Assets/Shader/VertexShader/VS_TestLight_Target.glsl";
    static const char* fsPath        = ":/Assets/Shader/FragmentShader/FS_TestLight_Target.glsl";
    auto               shaderProgram = make_shared<Graphics::ShaderProgram>(vsPath, fsPath, true);
    auto material       = make_shared<Graphics::BlinnPhongMaterial>(std::move(shaderProgram));
    material->shininess = 16.0f;
    material->albedo    = Utils::loadTextureFromQrc(
        ":/Assets/Images/Textures/brickwall.jpg", Graphics::TextureWrapMode::Repeat,
        Graphics::TextureFilterMode::LinearMipmapLinear, Graphics::TextureFilterMode::Nearest
    );
    material->normal = Utils::loadTextureFromQrc(
        ":/Assets/Images/Textures/brickwall_normal.jpg", Graphics::TextureWrapMode::Repeat,
        Graphics::TextureFilterMode::LinearMipmapLinear, Graphics::TextureFilterMode::Nearest
    );
    return material;
}

shared_ptr<Graphics::Material> createTestLightLight() {
    static const char* vsPath        = ":/Assets/Shader/VertexShader/VS_TestLight_Light.glsl";
    static const char* fsPath        = ":/Assets/Shader/FragmentShader/FS_TestLight_Light.glsl";
    auto               shaderProgram = make_shared<Graphics::ShaderProgram>(vsPath, fsPath, true);
    return make_shared<Graphics::Material>(std::move(shaderProgram));
}

shared_ptr<Graphics::BlinnPhongMaterial> createTestLightTarget() {
    static const char* vsPath        = ":/Assets/Shader/VertexShader/VS_TestLight_Target.glsl";
    static const char* fsPath        = ":/Assets/Shader/FragmentShader/FS_TestLight_Target.glsl";
    auto               shaderProgram = make_shared<Graphics::ShaderProgram>(vsPath, fsPath, true);
    auto material    = make_shared<Graphics::BlinnPhongMaterial>(std::move(shaderProgram));
    material->albedo = Utils::loadTextureFromQrc(
        ":/Assets/Images/Textures/container2.png", Graphics::TextureWrapMode::Repeat,
        Graphics::TextureFilterMode::LinearMipmapLinear, Graphics::TextureFilterMode::Nearest
    );
    material->specular = Utils::loadTextureFromQrc(
        ":/Assets/Images/Textures/container2_specular.png", Graphics::TextureWrapMode::Repeat,
        Graphics::TextureFilterMode::LinearMipmapLinear, Graphics::TextureFilterMode::Nearest
    );
    material->shininess = 32.0f;
    return material;
}

shared_ptr<Graphics::BlinnPhongMaterial> createTranslucentWindow() {
    static const char* vsPath        = ":/Assets/Shader/VertexShader/VS_Default_BlinnPhong.glsl";
    static const char* fsPath        = ":/Assets/Shader/FragmentShader/FS_BlendAlbedoColor.glsl";
    auto               shaderProgram = make_shared<Graphics::ShaderProgram>(vsPath, fsPath, true);
    auto material    = make_shared<Graphics::BlinnPhongMaterial>(std::move(shaderProgram));
    material->albedo = Utils::loadTextureFromQrc(
        ":/Assets/Images/Textures/window.png",
        Graphics::TextureWrapMode::ClampToEdge,  // 注意透明贴图要用 ClampToEdge
        Graphics::TextureFilterMode::LinearMipmapLinear, Graphics::TextureFilterMode::Nearest
    );
    material->shininess = 32.0f;
    return material;
}

shared_ptr<Graphics::BlinnPhongMaterial> createGrass() {
    static const char* vsPath        = ":/Assets/Shader/VertexShader/VS_Default_BlinnPhong.glsl";
    static const char* fsPath        = ":/Assets/Shader/FragmentShader/FS_BlendAlbedoColor.glsl";
    auto               shaderProgram = make_shared<Graphics::ShaderProgram>(vsPath, fsPath, true);
    auto material    = make_shared<Graphics::BlinnPhongMaterial>(std::move(shaderProgram));
    material->albedo = Utils::loadTextureFromQrc(
        ":/Assets/Images/Textures/grass.png", Graphics::TextureWrapMode::ClampToEdge,
        Graphics::TextureFilterMode::LinearMipmapLinear, Graphics::TextureFilterMode::Nearest
    );
    material->shininess = 32.0f;
    return material;
}

shared_ptr<Graphics::Material> getOutlineMaterial() {
    static shared_ptr<Graphics::Material> outlineMaterial{};
    static const char*                    vsPath = ":/Assets/Shader/VertexShader/VS_Outline.glsl";
    static const char*                    fsPath = ":/Assets/Shader/FragmentShader/FS_Outline.glsl";
    if (!outlineMaterial) {
        auto shaderProgram = make_shared<Graphics::ShaderProgram>(vsPath, fsPath, true);
        outlineMaterial    = make_shared<Graphics::Material>(std::move(shaderProgram));
    }
    return outlineMaterial;
}

shared_ptr<Graphics::FrameBufferMaterial>
createFrameBufferMaterial(shared_ptr<Graphics::FrameBuffer> frameBuffer) {
    static const char* vsPath        = ":/Assets/Shader/VertexShader/VS_PostProcess.glsl";
    static const char* fsPath        = ":/Assets/Shader/FragmentShader/FS_PostProcess.glsl";
    auto               shaderProgram = make_shared<Graphics::ShaderProgram>(vsPath, fsPath, true);
    auto               material      = make_shared<Graphics::FrameBufferMaterial>(
        std::move(shaderProgram), std::move(frameBuffer)
    );
    return material;
}

shared_ptr<Graphics::MRTFrameBufferMaterial>
createMRTFrameBufferMaterial(shared_ptr<Graphics::MRTFrameBuffer> frameBuffer) {
    static const char* vsPath        = ":/Assets/Shader/VertexShader/VS_PostProcess.glsl";
    static const char* fsPath        = ":/Assets/Shader/FragmentShader/FS_PostProcessMRT.glsl";
    auto               shaderProgram = make_shared<Graphics::ShaderProgram>(vsPath, fsPath, true);
    auto               material      = make_shared<Graphics::MRTFrameBufferMaterial>(
        std::move(shaderProgram), std::move(frameBuffer)
    );
    return material;
}


shared_ptr<Graphics::SkyboxMaterial> createSkyboxMaterial() {
    static const char* vsPath        = ":/Assets/Shader/VertexShader/VS_CubeMap.glsl";
    static const char* fsPath        = ":/Assets/Shader/FragmentShader/FS_CubeMap.glsl";
    static const char* skyboxDirPath = ":/Assets/Images/Textures/skybox";
    auto               skyboxTexture = Utils::loadTextureCubeFromQrc(skyboxDirPath, ".jpg");
    auto               shaderProgram = make_shared<Graphics::ShaderProgram>(vsPath, fsPath, true);
    auto               material =
        make_shared<Graphics::SkyboxMaterial>(std::move(skyboxTexture), std::move(shaderProgram));
    return material;
}

shared_ptr<Graphics::BlinnPhongMaterial> createInstanceModel() {
    static const char* vsPath        = ":/Assets/Shader/VertexShader/VS_InstanceModel.glsl";
    static const char* fsPath        = ":/Assets/Shader/FragmentShader/FS_InstanceModel.glsl";
    auto               shaderProgram = make_shared<Graphics::ShaderProgram>(vsPath, fsPath, true);
    auto material    = make_shared<Graphics::BlinnPhongMaterial>(std::move(shaderProgram));
    material->albedo = Utils::loadTextureFromQrc(
        ":/Assets/Images/Textures/container2.png", Graphics::TextureWrapMode::Repeat,
        Graphics::TextureFilterMode::LinearMipmapLinear, Graphics::TextureFilterMode::Nearest
    );
    material->specular = Utils::loadTextureFromQrc(
        ":/Assets/Images/Textures/container2_specular.png", Graphics::TextureWrapMode::Repeat,
        Graphics::TextureFilterMode::LinearMipmapLinear, Graphics::TextureFilterMode::Nearest
    );
    material->shininess = 32.0f;
    return material;
}

shared_ptr<Graphics::Material> createDebugArrowMaterial() {
    static const char* vsPath        = ":/Assets/Shader/VertexShader/VS_DebugArrow.glsl";
    static const char* fsPath        = ":/Assets/Shader/FragmentShader/FS_DebugArrow.glsl";
    auto               shaderProgram = make_shared<Graphics::ShaderProgram>(vsPath, fsPath, true);
    auto               material      = make_shared<Graphics::Material>(std::move(shaderProgram));
    return material;
}

shared_ptr<Graphics::Material> createGaussianBlurMaterial() {
    static const char* vsPath        = ":/Assets/Shader/VertexShader/VS_SimplePostProcess.glsl";
    static const char* fsPath        = ":/Assets/Shader/FragmentShader/FS_GaussianBlur.glsl";
    auto               shaderProgram = make_shared<Graphics::ShaderProgram>(vsPath, fsPath, true);
    auto               material      = make_shared<Graphics::Material>(std::move(shaderProgram));
    return material;
}

shared_ptr<Graphics::Material> createWriteBackGaussianBlurMaterial() {
    static const char* vsPath        = ":/Assets/Shader/VertexShader/VS_SimplePostProcess.glsl";
    static const char* fsPath        = ":/Assets/Shader/FragmentShader/FS_GaussianBlurWriteBack.glsl";
    auto               shaderProgram = make_shared<Graphics::ShaderProgram>(vsPath, fsPath, true);
    auto               material      = make_shared<Graphics::Material>(std::move(shaderProgram));
    return material;
}

}  // namespace YAGE::Extends::Materials
