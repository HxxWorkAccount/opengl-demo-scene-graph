#include <string>
#include <vector>
#include <random>
#include "MiscScene.h"
#include "Utils/ResourceUtils.h"
#include "Manager/GameContext.h"
#include "Graphics/Mesh.h"
#include "Graphics/Material.h"
#include "Graphics/FrameBuffer.h"
#include "Extends/Meshes/MiscMeshes.h"
#include "Extends/Materials/MiscMaterials.h"
#include "Extends/Components/TestComponent.h"
#include "Extends/Components/Light.h"
#include "Extends/Components/CameraPitch.h"
#include "Extends/Components/CameraMove.h"

namespace YAGE::Extends::Scenes {
using namespace std;
using Game::Scene;

/*====-------------- Load Scene --------------====*/

void loadPlaygroundScene(Scene* scene) {
    using Extends::Components::TestComponent;

    auto material = Extends::Materials::createPlayground();
    auto mesh     = Meshes::createCube(std::move(material));

    const glm::vec3 cubPositions[] = {
        glm::vec3(0.0f, 0.0f, 0.0f),    glm::vec3(2.0f, 5.0f, -15.0f),
        glm::vec3(-1.5f, -2.2f, -2.5f), glm::vec3(-3.8f, -2.0f, -12.3f),
        glm::vec3(2.4f, -0.4f, -3.5f),  glm::vec3(-1.7f, 3.0f, -7.5f),
        glm::vec3(1.3f, -2.0f, -2.5f),  glm::vec3(1.5f, 2.0f, -2.5f),
        glm::vec3(1.5f, 0.2f, -1.5f),   glm::vec3(-1.3f, 1.0f, -1.5f)
    };
    for (const auto& pos: cubPositions) {
        auto gameObject = scene->createGameObject("Cube", mesh);
        gameObject->transform().localPosition(pos);
        // gameObject->addComponent<TestComponent>();
    }

    Components::Camera* mainCamera = nullptr;
    addCamera(scene, mainCamera);
}

void loadTestLightScene(Scene* scene) {
    using Game::Camera;

    auto lightMaterial = Extends::Materials::createTestLightLight();
    lightMaterial->onAfterUsed([](const Graphics::Material& material) {
        material.shaderProgramPtr()->setUniform("color", glm::vec3(1.0f, 1.0f, 1.0f) * 10.0f);  // hdr
        return false;
    });
    auto boxMaterial   = Extends::Materials::createTestLightTarget();
    auto brickMaterial = Extends::Materials::createBrick();

    // 创建平行光源
    auto parallelLightObj =
        scene->createGameObject("Parallel Light", Meshes::createRectangularPrism(lightMaterial));
    parallelLightObj->transform().localPosition(glm::vec3(-5.0f, 2.0f, -5.0f));
    parallelLightObj->transform().localScale(glm::vec3(0.2f, 0.2f, 0.2f));
    auto parallelLight = parallelLightObj->addComponent<Components::ParallelLight>("parallelLight");
    // parallelLightObj->addComponent<Components::TestComponent>();
    // 光源调亮一点，适配 HDR
    parallelLight->ambient  = glm::vec3(0.1f, 0.1f, 0.1f) * 2.0f;
    parallelLight->diffuse  = glm::vec3(0.5f, 0.5f, 0.5f) * 2.0f;
    parallelLight->specular = glm::vec3(0.8f, 0.8f, 0.8f) * 2.0f;
    // parallelLightObj->transform().lookAt(glm::vec3(0.0f, 0.0f, 0.0f));
    parallelLightObj->transform().lookAt(glm::vec3(0.0f, 0.0f, 0.0f));
    parallelLightObj->setRenderMask(Game::RenderMask::light);
    // parallelLightObj->transform().lookBack(glm::vec3(0.0f, 0.5f, 0.0f));

    // 创建点光源
    auto pointLightMaterial = Extends::Materials::createTestLightLight();
    pointLightMaterial->onAfterUsed([](const Graphics::Material& material) {
        material.shaderProgramPtr()->setUniform("color", glm::vec3(1.0f, 1.0f, 1.0f) * 15.0f);
        return false;
    });
    auto pointLightObj =
        scene->createGameObject("Point Light", Meshes::createSphere(pointLightMaterial));
    pointLightObj->transform().localPosition(glm::vec3(0.0f, 4.8f, -2.4f));
    pointLightObj->transform().localScale(glm::vec3(0.3f, 0.3f, 0.3f));
    pointLightObj->setRenderMask(Game::RenderMask::light);
    auto pointLight       = pointLightObj->addComponent<Components::PointLight>("pointLight");
    pointLight->constant  = 1.0f;
    pointLight->linear    = 0.12f;
    pointLight->quadratic = 0.1f;
    pointLight->ambient   = glm::vec3(0.1f, 0.1f, 0.1f) * 5.0f;
    pointLight->diffuse   = glm::vec3(0.8f, 0.8f, 0.8f) * 5.0f;
    pointLight->specular  = glm::vec3(1.0f, 1.0f, 1.0f) * 5.0f;

    // 创建聚光灯光源
    auto spotLightObj = scene->createGameObject("Spot Light", Meshes::createRectangularPrism(lightMaterial));
    spotLightObj->transform().localPosition(glm::vec3(3.5f, 2.0f, -7.0f));
    spotLightObj->transform().localScale(glm::vec3(0.2f, 0.2f, 0.2f));
    auto spotLight = spotLightObj->addComponent<Components::SpotLight>("spotLight");
    spotLightObj->transform().lookAt(glm::vec3(0.0f, 0.2f, 0.0f));
    spotLightObj->setRenderMask(Game::RenderMask::light);

    // 创建地板
    // auto groundObj = addGround(scene);
    // groundObj->setRenderMask(Game::RenderMask::debug); // 显示切线空间

    // 创建特殊目标
    auto targetSphere = scene->createGameObject("Target Sphere", Meshes::createSphere(brickMaterial));
    targetSphere->transform().localPosition(glm::vec3(5.0f, 0.0f, -4.0f));
    // targetSphere->setRenderMask(Game::RenderMask::debug); // 显示切线空间
    // 创建特殊箱子
    auto box = scene->createGameObject("Target Box", Meshes::createCube(brickMaterial));
    box->transform().localPosition(glm::vec3(0.0f, 0.5f, -3.0f));
    box->transform().localEulerAngles(glm::vec3(25.0f, 45.0f, 35.0f));  // 添加旋转以检查法线正确性
    box->setRenderMask(Game::RenderMask::debug); // 显示切线空间

    // 加载模型
    // auto model = Utils::loadModelFromFile(
    //     *scene, "Assets/Models/Backpack/backpack.obj", "Bag", boxMaterial->shaderProgramPtr()
    // );
    // model->transform().localPosition(glm::vec3(0.0f, 2.0f, 0.0f));
    // model->transform().localEulerAngles(glm::vec3(0.0f, glm::radians(180.0f), 0.0f));

    // 创建箱子
    const vector<glm::vec3> positions = {
        glm::vec3(1.3f, -2.0f, -2.5f),  glm::vec3(2.0f, 5.0f, -7.3f),
        glm::vec3(-1.5f, -2.2f, -2.5f), glm::vec3(-3.8f, -2.0f, -8.3f),
        glm::vec3(1.5f, 0.2f, -1.5f),   glm::vec3(-1.3f, 1.0f, -1.5f)
    };
    for (size_t i = 0; i < positions.size(); ++i) {
        auto targetCube = scene->createGameObject("Target Cube", Meshes::createCube(boxMaterial));
        targetCube->transform().localPosition(positions[i]);
        targetCube->transform().localEulerAngles(glm::vec3(i * 25.0f, i * 35.0f, 0.0f));
        // targetCube->setRenderMask(Game::RenderMask::debug); // 显示切线空间
    }

    // 创建窗户
    // auto                    windowMaterial  = Extends::Materials::createTranslucentWindow();
    // auto                    windowMesh      = Meshes::createQuad(windowMaterial);
    // const vector<glm::vec3> windowPositions = {
    //     glm::vec3(0.0f, 0.0f, -2.0f), glm::vec3(2.0f, 0.0f, -5.0f), glm::vec3(-1.5f, 0.0f, 3.0f),
    //     glm::vec3(-3.8f, 0.0f, 2.0f)
    // };
    // for (size_t i = 0; i < windowPositions.size(); ++i) {
    //     auto windowObject = scene->createGameObject("Window", windowMesh);
    //     windowObject->transform().localPosition(windowPositions[i]);
    //     // windowObject->setRenderMask(Game::RenderMask::debug); // 显示切线空间
    // }

    // 创建草
    // auto grassMaterial = Extends::Materials::createGrass();
    // auto grassMesh     = Meshes::createQuad(std::move(grassMaterial));
    // auto grassObject   = scene->createGameObject("Grass", grassMesh);
    // grassObject->transform().localPosition(glm::vec3(0.0f, 0.0f, -1.0f));
    // grassObject->transform().rotateAround(glm::vec3(1.0f, 0.0f, 0.0f), glm::radians(-90.0f), true);

    // 创建大量实例
    addLotsInstance(scene);

    // 创建 skybox
    addSkybox(scene);

    // frame buffer 开启 hdr
    // auto frameBuffer = std::make_shared<Graphics::FrameBuffer>(Graphics::FrameBufferSpec{1920, 1080, true});
    auto frameBuffer =
        std::make_shared<Graphics::MRTFrameBuffer>(Graphics::FrameBufferSpec{1920, 1080, true}, 2);

    // 创建相机
    Components::Camera* bufferCamera = nullptr;
    auto                cameraParent = addCamera(scene, bufferCamera);
    cameraParent->transform().localPosition(glm::vec3(-1.0f, 1.0f, 3.0f));
    bufferCamera->depth(2);
    bufferCamera->targetFramebuffer(frameBuffer);

    // 创建 Frame Buffer 相机
    auto mainCameraObject = scene->createGameObject("Main Camera");
    mainCameraObject->transform().localPosition(glm::vec3(-1.0f, 1.0f, 3.0f));
    // bufferCameraObject->transform().localPosition(parallelLight->transform().position());
    // bufferCameraObject->transform().lookAt(glm::vec3(0.0f, 0.5f, 0.0f));
    auto mainCamera = mainCameraObject->addComponent<Components::Camera>();
    // bufferCamera->projectionType(Components::Camera::ProjectionType::Orthographic);
    // 这里感觉是 qt + glad 有问题，paintGL 调用时切换 frameBuffer 之后无法恢复原屏幕缓冲
    mainCamera->depth(1);
    scene->mainCamera(mainCamera);

    // 添加后处理
    auto bloomContext = make_shared<BloomEffectContext>();
    addBloomEffect(scene, bloomContext, frameBuffer);
    
    // 创建使用 Frame Buffer 的对象及其材质
    // auto frameBufferMaterial = Extends::Materials::createFrameBufferMaterial(bloomContext->m_buffer1);
    auto frameBufferMaterial = Extends::Materials::createMRTFrameBufferMaterial(frameBuffer);
    auto frameBufferMesh     = Meshes::createQuad(std::move(frameBufferMaterial));
    // auto frameBufferMesh     = Meshes::createQuad(parallelLight->bufferMaterial());
    auto frameBufferObject = scene->createGameObject("Post Processing Object", frameBufferMesh);
    frameBufferObject->transform().localPosition(glm::vec3(-3.2f, 0.0f, -2.3f));
    frameBufferObject->renderEffect(Game::RenderEffect::postProcessing);
}

/*====-------------- Add Objects --------------====*/

Game::GameObject* addCamera(Scene* scene, Components::Camera*& cameraComponent) {
    auto cameraParent = scene->createGameObject("Camera Parent");
    auto camera       = scene->createGameObject("Camera");
    camera->transform().parent(&cameraParent->transform());
    cameraParent->addComponent<Components::CameraMove>();
    cameraComponent = camera->addComponent<Components::Camera>();
    camera->addComponent<Components::CameraPitch>();
    return cameraParent;
}

Game::GameObject* addGround(Scene* scene) {
    auto              groundMaterial = Extends::Materials::createCheckboard();
    Game::GameObject* ground =
        scene->createGameObject("Ground", Meshes::createPlane(8.0f, groundMaterial));
    ground->transform().localPosition(glm::vec3(0.0f, -0.5f, 0.0f));
    return ground;
}

Game::GameObject* addSkybox(Scene* scene) {
    auto skyboxMaterial = Extends::Materials::createSkyboxMaterial();
    auto skyboxMesh     = Meshes::createSkybox(std::move(skyboxMaterial));
    auto skyboxObject   = scene->createGameObject("Skybox", skyboxMesh);
    skyboxObject->transform().localPosition(glm::vec3(0.0f, 0.0f, 0.0f));
    skyboxObject->renderEffect(Game::RenderEffect::skybox);
    return skyboxObject;
}

Game::GameObject* addLotsInstance(Scene* scene, size_t count) {
    Game::GameObject* parent   = scene->createGameObject("Instance Parent");
    auto              material = Extends::Materials::createInstanceModel();
    auto              mesh     = Meshes::createInstanceCube(std::move(material));

    std::random_device               rd;
    std::mt19937                     gen(rd());
    std::uniform_real_distribution<> radius_dis(50.0f, 80.0f);  // 半径在 [150, 250] 之间浮动
    std::uniform_real_distribution<> y_dis(-2.0f, 2.0f);        // Y 轴在 [-20, 20] 之间浮动
    std::uniform_real_distribution<> rot_dis(0.0f, 360.0f);     // 旋转角度在 [0, 360] 度之间

    for (size_t i = 0; i < count; ++i) {
        auto instanceObject = scene->createGameObject("Instance Object", mesh);
        instanceObject->transform().parent(&parent->transform());
        instanceObject->renderEffect(Game::RenderEffect::modelInstance);

        // 半径有浮动范围
        float radius = radius_dis(gen);
        float angle  = (float)i / (float)count * 360.0f;

        // 物体更加分散（通过半径和Y轴）
        float x = radius * cos(glm::radians(angle));
        float z = radius * sin(glm::radians(angle));
        float y = y_dis(gen);  // Y 轴也更加分散

        instanceObject->transform().localPosition(glm::vec3(x, y, z));

        // 添加随机旋转
        instanceObject->transform()
            .localEulerAngles(glm::vec3(rot_dis(gen), rot_dis(gen), rot_dis(gen)));
    }

    return parent;
}

/*====-------------- Add Post Effects --------------====*/

BloomEffectContext::BloomEffectContext() {
    m_quad   = Meshes::createQuad();
    m_buffer1 = make_shared<Graphics::FrameBuffer>(Graphics::FrameBufferSpec{1920, 1080, true});
    m_buffer2 = make_shared<Graphics::FrameBuffer>(Graphics::FrameBufferSpec{1920, 1080, true});
    m_gaussianBlurMaterial = Materials::createGaussianBlurMaterial();
    m_writeBackGaussianBlurMaterial = Materials::createWriteBackGaussianBlurMaterial();
}

void addBloomEffect(
    Scene*                            scene,
    shared_ptr<BloomEffectContext>    context,
    shared_ptr<Graphics::MRTFrameBuffer> mainCameraBuffer
) {
    const GLuint iterationCount = 5;  // 高斯模糊迭代次数
    auto         effectFunc     = [context, mainCameraBuffer]() {
        // qDebug() << "----- start gaussian blur iteration -----";
        for (GLuint i = 0; i < iterationCount * 2; i++) {
            bool horizontal = (i % 2 == 0);  // 先横后纵

            // 绑定缓冲区
            if (horizontal) context->m_buffer2->bind();
            else context->m_buffer1->bind();

            auto onAfterUsed =
                [i, horizontal, &context, &mainCameraBuffer](const Graphics::Material& material) {
                // qDebug() << "gaussian blur iteration: " << i << horizontal;
                const auto& shaderProgram = material.shaderProgram();
                shaderProgram.setUniform("horizontal", horizontal);
                // 设置纹理单元
                if (i == 0) {
                    // qDebug() << "first iteration, bind main camera buffer";
                    mainCameraBuffer->activeColor(6, 1);  // 第一次从 main camera 的缓冲读取
                } else if (horizontal)
                    context->m_buffer1->activeColor(6, 0);
                else
                    context->m_buffer2->activeColor(6, 0);
                shaderProgram.setUniform("image", 6);
                return true;
            };

            glDisable(GL_DEPTH_TEST);
            glDisable(GL_STENCIL_TEST);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
            glDisable(GL_CULL_FACE);
            context->m_quad->draw(context->m_gaussianBlurMaterial, onAfterUsed);

            // 解绑缓冲区
            if (horizontal) context->m_buffer2->unbind();
            else context->m_buffer1->unbind();
        }
        // qDebug() << "----- end gaussian blur iteration -----";

        // 绑定相机缓冲区，写回结果
        mainCameraBuffer->bind();
        auto onAfterUsed = [&context](const Graphics::Material& material) {
            const auto& shaderProgram = material.shaderProgram();
            context->m_buffer1->activeColor(6, 0);
            shaderProgram.setUniform("image", 6);
            return true;
        };
        context->m_quad->draw(context->m_writeBackGaussianBlurMaterial, onAfterUsed); 
        mainCameraBuffer->unbind();
    };
    scene->addPostDrawAction(effectFunc);
}

}  // namespace YAGE::Extends::Scenes
