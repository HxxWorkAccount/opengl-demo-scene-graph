#pragma once
#include "Game/IComponent.h"

namespace YAGE::Extends::Components {
using Game::IComponent;

class TestComponent : public IComponent
{
    using IComponent::IComponent;

protected:
    void awake() override;
    void onEnable() override;
    void start() override;

    void update() override;

    void onDisable() override;
    void onDestroy() override;
};

}  // namespace YAGE::Game::Component
