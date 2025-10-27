#pragma once
#include <vector>
#include <memory>
#include <string>
#include <chrono>
#include <functional>
#include <unordered_set>
#include <unordered_map>
#include "GameContext.h"
#include "Game/Scene.h"
#include "Game/GameObject.h"
#include "Game/IComponent.h"
#include "Graphics/OpenGLRenderer.h"
#include <glad/glad.h>

namespace YAGE::Manager {
using std::function;
using std::shared_ptr;
using std::string;
using std::unique_ptr;
using std::unordered_map;
using std::unordered_set;
using std::vector;
using std::chrono::milliseconds;

enum class EngineState {
    uninitialized,  // 未初始化
    initialized,    // 已初始化
    updating,       // 正在运行逻辑
    rendering,      // 正在渲染
    stopped,        // 已停止
};

/* TODO == hxx 提供 refGenerator，为 gameobject 和 component 的引用提供封装，避免持有者不知道失效了 */
class GameEngine
{
public:
    static GameEngine& instance() {
        static GameEngine instance;  // 单例模式
        return instance;
    }

private:
    EngineState                          m_state = EngineState::uninitialized;
    unique_ptr<Game::Scene>              m_currScene{};  // 目前不支持多场景
    unique_ptr<Graphics::OpenGLRenderer> m_renderer;     // 渲染器

    GameEngine();
    ~GameEngine()                                = default;
    GameEngine(const GameEngine&)                = delete;
    GameEngine& operator=(const GameEngine&)     = delete;
    GameEngine(GameEngine&&) noexcept            = delete;
    GameEngine& operator=(GameEngine&&) noexcept = delete;

public:
    Graphics::OpenGLRenderer& renderer() {
        return *m_renderer;
    }

    EngineState state() const {
        return m_state;
    }

    /*====-------------- Game --------------====*/
public:
    void init(GLADloadproc getProcAddressFunc);
    void update(milliseconds deltaTimeMs, milliseconds totalTimeMs);
    void render(milliseconds deltaTimeMs, milliseconds totalTimeMs);
    void stop();

    /*====-------------- Scene --------------====*/
public:
    Game::Scene* currScene() {
        return m_currScene.get();
    }
    Game::Scene* getScene(const Game::GameObject* gameObject) {
        if (m_currScene && m_currScene->contains(const_cast<Game::GameObject*>(gameObject)))
            return m_currScene.get();
        return nullptr;
    }
};

}  // namespace YAGE::Manager
