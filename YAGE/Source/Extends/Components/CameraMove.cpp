#include <QDebug>
#include <QPointF>
#include "CameraMove.h"
#include "Manager/InputManager.h"
#include "Manager/GameContext.h"
#include "Utils/MathUtils.h"

namespace YAGE::Extends::Components {

std::pair<type_index, json> CameraMove::toJson() const {
    auto pair                = Game::IComponent::toJson();
    pair.second["moveSpeed"] = m_moveSpeed;
    pair.second["lookSpeed"] = m_lookSpeed;
    return pair;
}

void CameraMove::start() {
    // qDebug() << "CameraMove start called.";
    // auto& trans = transform();
    // trans.localPosition(glm::vec3(0.0f, 2.0f, -3.0f));
    // trans.lookAt(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0, 1, 0));
}

void CameraMove::update() {
    auto& trans = transform();
    auto& input = Manager::InputManager::instance();
    // float deltaTime = Manager::GameContext::logicContext.deltaTimeMs.count() * 0.001f;
    // float totalTime = Manager::GameContext::logicContext.totalTimeMs.count() * 0.001f;

    if (input.mouseLock()) {
        handleInput();
    }
}

void CameraMove::handleInput() {
    auto& trans     = transform();
    auto& input     = Manager::InputManager::instance();
    float deltaTime = Manager::GameContext::logicContext.deltaTimeMs.count() * 0.001f;

    /* keyboard */
    if (input.isKeyPressed(Qt::Key_W)) {
        trans.translate(-trans.forward() * m_moveSpeed * deltaTime);
    }
    if (input.isKeyPressed(Qt::Key_S)) {
        trans.translate(trans.forward() * m_moveSpeed * deltaTime);
    }
    if (input.isKeyPressed(Qt::Key_A)) {
        trans.translate(-trans.right() * m_moveSpeed * deltaTime);
    }
    if (input.isKeyPressed(Qt::Key_D)) {
        trans.translate(trans.right() * m_moveSpeed * deltaTime);
    }
    if (input.isKeyPressed(Qt::Key_Space)) {
        trans.translate(glm::vec3(0.0f, 1.0f, 0.0f) * m_moveSpeed * deltaTime);
    }
    if (input.isKeyPressed(Qt::Key_Shift)) {
        trans.translate(glm::vec3(0.0f, -1.0f, 0.0f) * m_moveSpeed * deltaTime);
    }

    /* view */
    // 鼠标问题太多，改为用键盘移动视角
    float yaw = 0.0f;
    if (input.isKeyPressed(Qt::Key_Left)) yaw -= 1;
    if (input.isKeyPressed(Qt::Key_Right)) yaw += 1;

    auto worldEuler = trans.eulerAngles();
    yaw             = -yaw * m_lookSpeed * deltaTime;
    trans.rotateAround(glm::vec3(0.0f, 1.0f, 0.0f), yaw, true);

    // qDebug(
    // ) << "yaw:"
    //   << yaw << "world euler:" << glm::degrees(worldEuler.x) << glm::degrees(worldEuler.y)
    //   << glm::degrees(worldEuler.z);
}

}  // namespace YAGE::Extends::Components
