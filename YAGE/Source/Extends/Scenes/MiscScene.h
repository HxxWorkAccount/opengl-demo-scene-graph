#pragma once
#include <memory>
#include "Game/Scene.h"
#include "Game/GameObject.h"
#include "Extends/Components/Camera.h"
#include "Graphics/Mesh.h"
#include "Graphics/Shader.h"
#include "Graphics/Material.h"
#include "Graphics/FrameBuffer.h"

namespace YAGE::Extends::Scenes {
using std::shared_ptr;
using Game::Scene;

/*====-------------- Load Scene --------------====*/

void loadPlaygroundScene(Scene* scene);
void loadTestLightScene(Scene* scene);

/*====-------------- Add Objects --------------====*/

Game::GameObject* addCamera(Scene*, Components::Camera*& cameraComponent);

Game::GameObject* addGround(Scene* scene);

Game::GameObject* addSkybox(Scene* scene);

Game::GameObject* addLotsInstance(Scene* scene, size_t count = 1000);

/*====-------------- Add Post Effects --------------====*/

struct BloomEffectContext
{
    shared_ptr<Graphics::Mesh> m_quad;
    shared_ptr<Graphics::FrameBuffer> m_buffer1;
    shared_ptr<Graphics::FrameBuffer> m_buffer2;
    shared_ptr<Graphics::Material> m_gaussianBlurMaterial;
    shared_ptr<Graphics::Material> m_writeBackGaussianBlurMaterial;

    BloomEffectContext();
};

void addBloomEffect(Scene* scene, shared_ptr<BloomEffectContext> context, shared_ptr<Graphics::MRTFrameBuffer> mainCameraBuffer);

}
