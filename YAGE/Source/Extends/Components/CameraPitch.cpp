#include <QDebug>
#include <QPointF>
#include "CameraPitch.h"
#include "Manager/InputManager.h"
#include "Manager/GameContext.h"
#include "Utils/MathUtils.h"

namespace YAGE::Extends::Components {

std::pair<type_index, json> CameraPitch::toJson() const {
    auto pair                    = Game::IComponent::toJson();
    pair.second["lookSpeed"]     = m_lookSpeed;
    pair.second["lookUpLimit"]   = m_lookUpLimit;
    pair.second["lookDownLimit"] = m_lookDownLimit;
    return pair;
}

void CameraPitch::start() { }

void CameraPitch::update() {
    auto& trans     = transform();
    auto& input     = Manager::InputManager::instance();
    float deltaTime = Manager::GameContext::logicContext.deltaTimeMs.count() * 0.001f;
    // float totalTime = Manager::GameContext::logicContext.totalTimeMs.count() * 0.001f;

    if (input.mouseLock()) {
        if (input.isKeyPressed(Qt::Key_Escape)) {
            input.mouseLock(false);
        } else {
            handleInput();
        }
    } else {
        if (input.isMouseButtonPressed(Qt::LeftButton)) {
            input.mouseLock(true);
        }
    }

    // 随着时间旋转
    // trans.rotateAround(glm::vec3(0.0f, 1.0f, 0.0f), deltaTime * 100);
    // glm::vec3 euler = trans.localEulerAngles();
    // qDebug() << "Current rotation:" << glm::degrees(euler.x) << glm::degrees(euler.y) << glm::degrees(euler.z);

    // trans.localPosition(glm::vec3(-0.0f, 0.5f, 1.0f));
    // trans.localScale(
    //     glm::vec3(glm::abs(glm::sin(totalTime)), glm::abs(glm::sin(totalTime)), 1.0f)
    // );
}

void CameraPitch::handleInput() {
    auto& trans     = transform();
    auto& input     = Manager::InputManager::instance();
    float deltaTime = Manager::GameContext::logicContext.deltaTimeMs.count() * 0.001f;

    /* view */
    // 鼠标问题太多，改为用键盘移动视角
    float pitch = 0.0f;
    if (input.isKeyPressed(Qt::Key_Up)) pitch += 1;
    if (input.isKeyPressed(Qt::Key_Down)) pitch -= 1;

    auto euler    = trans.localEulerAngles();
    auto pitchRad = glm::radians(pitch * m_lookSpeed * deltaTime);
    if (euler.x + pitchRad > glm::radians(m_lookUpLimit)) {
        euler.x = glm::radians(m_lookUpLimit);
        // trans.localEulerAngles(euler);
    } else if (euler.x + pitchRad < glm::radians(m_lookDownLimit)) {
        euler.x = glm::radians(m_lookDownLimit);
        // trans.localEulerAngles(euler);
    } else {
        euler.x = euler.x + pitchRad;
        // trans.rotateAround(trans.right(), pitch * m_lookSpeed);
    }
    trans.localEulerAngles(euler);
    // qDebug() << "pitch:" << glm::degrees(pitchRad) << "euler:" << glm::degrees(euler.x) << glm::degrees(euler.y)
    //          << glm::degrees(euler.z);
}

}  // namespace YAGE::Extends::Components
