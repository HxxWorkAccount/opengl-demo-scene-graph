#include "TestComponent.h"
#include "Game/GameObject.h"
#include "Manager/GameContext.h"
#include <QDebug>

namespace YAGE::Extends::Components {

void TestComponent::awake() { 
    // qDebug() << "TestComponent awake called.";
}

void TestComponent::onEnable() { 
    // qDebug() << "TestComponent onEnable called.";
}

void TestComponent::start() {
    // qDebug() << "TestComponent start called.";
    auto& trans = transform();
}

void TestComponent::update() { 
    // qDebug() << "TestComponent update called.";
    float deltaTime = Manager::GameContext::logicContext.deltaTimeMs.count() * 0.001f;
    float totalTime = Manager::GameContext::logicContext.totalTimeMs.count() * 0.001f;
    auto& trans = transform();
    // 随着时间转动
    trans.rotateAround(glm::vec3(0.0f, 1.0f, 0.0f), deltaTime * 100, false);

    // trans.localPosition(glm::vec3(-0.0f, 0.5f, 1.0f));
    // trans.localScale(
    //     glm::vec3(glm::abs(glm::sin(totalTime)), glm::abs(glm::sin(totalTime)), 1.0f)
    // );
}

void TestComponent::onDisable() { 
    // qDebug() << "TestComponent onDisable called.";    
}

void TestComponent::onDestroy() { 
    // qDebug() << "TestComponent onDestroy called.";    
}

}  // namespace YAGE::Game::Component
