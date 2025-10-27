#pragma once
#include <memory>
#include "Graphics/Mesh.h"

namespace YAGE::Extends::Meshes {
using std::shared_ptr;
using Graphics::Mesh;
using Graphics::Material;
using Graphics::ModelInstanceMesh;
using Graphics::DebugArrowMesh;

shared_ptr<Mesh> createTriangle(shared_ptr<Material> material = nullptr);

shared_ptr<Mesh> createRectangle(shared_ptr<Material> material = nullptr);

shared_ptr<Mesh> createCube(shared_ptr<Material> material = nullptr);
shared_ptr<Mesh> createRectangularPrism(shared_ptr<Material> material = nullptr);

shared_ptr<Mesh> createPlane(float size = 5.0f, shared_ptr<Material> material = nullptr);
shared_ptr<Mesh> createQuad(shared_ptr<Material> material = nullptr);

shared_ptr<Mesh> createSphere(shared_ptr<Material> material = nullptr, int segments = 16);

shared_ptr<Mesh> createSkybox(shared_ptr<Graphics::SkyboxMaterial> material);

shared_ptr<ModelInstanceMesh> createInstanceCube(shared_ptr<Material> material);
shared_ptr<DebugArrowMesh> createDebugArrow();

}
