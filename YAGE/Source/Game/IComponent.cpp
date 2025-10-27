#include <QDebug>
#include "IComponent.h"
#include "Game/GameObject.h"
#include "Manager/GameEngine.h"

namespace YAGE::Game {
using Manager::GameEngine;
using nlohmann::json;

std::pair<type_index, json> IComponent::toJson() const {
    json j;
    j["enabled"] = m_enabled;
    return {typeid(*this), j};
}

void IComponent::doAwake() {
    assert(m_state == ComponentState::none && "Component must be in initial state to awake.");
    awake();
    m_state = ComponentState::didAwake;
}

void IComponent::enableAndStart() {
    assert(m_state < ComponentState::didStart && "Component must be awake before enabling.");
    onEnable();
    m_state = ComponentState::didEnable;
    gameObject().scene()->setPendingAction(this, PendingComponentAction::start);
}

void IComponent::doStart() {
    assert(m_state < ComponentState::didStart && "Component must be enabled before starting.");
    start();
    m_state = ComponentState::didStart;
}

void IComponent::doDestroy() {
    onDestroy();
    m_enabled    = false;
    m_gameObject = nullptr;  // 销毁后不能再对 gameobject 访问
    m_state      = ComponentState::destroyed;
}

bool IComponent::enabled() const {
    return m_enabled && m_gameObject->activeInHierarchy();
}

void IComponent::enabled(bool value) {
    enabled(value, m_gameObject->activeInHierarchy());
}

void IComponent::enabled(bool value, bool activeInHierarchy) {
    if (!didAwake()) return;
    bool prevEnabled = m_enabled && activeInHierarchy;
    m_enabled        = value;
    bool currEnabled = m_enabled && activeInHierarchy;
    if (currEnabled && m_state < ComponentState::didStart) {
        enableAndStart();
    } else if (currEnabled == prevEnabled) {
        return;
    } else if (currEnabled) {
        onEnable();
    } else {
        onDisable();
    }
}

Transform& IComponent::transform() const {
    return m_gameObject->transform();
}

}  // namespace YAGE::Game
