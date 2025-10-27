#include <QDebug>
#include "GameEngine.h"
#include "InputManager.h"
#include "InspectManager.h"
#include "Game/GameObject.h"
#include "Graphics/Mesh.h"
#include "Extends/Materials/MiscMaterials.h"
#include "Utils/TemplateUtils.h"
#include "Extends/Scenes/MiscScene.h"

namespace YAGE::Manager {
using Game::ComponentState;
using Game::IComponent;

GameEngine::GameEngine() {
    m_renderer = std::make_unique<Graphics::OpenGLRenderer>();
}

void GameEngine::init(GLADloadproc getProcAddressFunc) {
    m_renderer->init(getProcAddressFunc);
    m_state = EngineState::initialized;

    m_currScene = std::make_unique<Game::Scene>();
    // m_currScene->load(Extends::Scenes::loadPlaygroundScene);
    m_currScene->load(Extends::Scenes::loadTestLightScene);
    
    InspectManager::instance().switchScene(nullptr, m_currScene.get());
}

void GameEngine::update(milliseconds deltaTimeMs, milliseconds totalTimeMs) {
    m_state = EngineState::updating;
    GameContext::logicContext = {deltaTimeMs, totalTimeMs};
    if (m_currScene) {
        m_currScene->update();
    }
    InputManager::instance().newFrame();
    InspectManager::instance().update();
}

void GameEngine::render(milliseconds deltaTimeMs, milliseconds totalTimeMs) {
    m_state = EngineState::rendering;
    GameContext::renderContext = {deltaTimeMs, totalTimeMs};
    if (m_currScene)
        m_currScene->draw();
}

void GameEngine::stop() {
    if (m_currScene) {
        m_currScene->unload();
        m_currScene.reset();
    }
    m_state = EngineState::stopped;
}

}  // namespace YAGE::Manager
