#pragma once
#include <memory>
#include "Graphics/Material.h"
#include "Graphics/FrameBuffer.h"
#include "Utils/ResourceUtils.h"

namespace YAGE::Extends::Materials {
using std::make_shared;
using std::shared_ptr;

shared_ptr<Graphics::Material> createTexturePractice();

shared_ptr<Graphics::Material> createPlayground();

shared_ptr<Graphics::BlinnPhongMaterial> createCheckboard();

shared_ptr<Graphics::BlinnPhongMaterial> createBrick();

shared_ptr<Graphics::Material> createTestLightLight();
shared_ptr<Graphics::BlinnPhongMaterial> createTestLightTarget();
shared_ptr<Graphics::BlinnPhongMaterial> createTranslucentWindow();
shared_ptr<Graphics::BlinnPhongMaterial> createGrass();

shared_ptr<Graphics::Material> getOutlineMaterial();

shared_ptr<Graphics::FrameBufferMaterial> createFrameBufferMaterial(shared_ptr<Graphics::FrameBuffer> frameBuffer);

shared_ptr<Graphics::MRTFrameBufferMaterial> createMRTFrameBufferMaterial(shared_ptr<Graphics::MRTFrameBuffer> frameBuffer);

shared_ptr<Graphics::SkyboxMaterial> createSkyboxMaterial();

shared_ptr<Graphics::BlinnPhongMaterial> createInstanceModel();

shared_ptr<Graphics::Material> createDebugArrowMaterial();

shared_ptr<Graphics::Material> createGaussianBlurMaterial();
shared_ptr<Graphics::Material> createWriteBackGaussianBlurMaterial();

};  // namespace YAGE::Graphics::Materials
