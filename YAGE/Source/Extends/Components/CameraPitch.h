#pragma once
#include "Game/IComponent.h"

namespace YAGE::Extends::Components {
using Game::IComponent;
using std::type_index;
using nlohmann::json;

class CameraPitch : public IComponent
{
    float m_lookSpeed = 70.0f;
    float m_lookUpLimit = 70.0f;
    float m_lookDownLimit = -60.0f;

public:
    using IComponent::IComponent;

    std::pair<type_index, json> toJson() const override;

private:
    void start() override;
    void update() override;

    void handleInput();
};

}  // namespace YAGE::Game::Component
