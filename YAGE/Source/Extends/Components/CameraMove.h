#pragma once
#include "Game/IComponent.h"

namespace YAGE::Extends::Components {
using Game::IComponent;
using std::type_index;
using nlohmann::json;

// 该组件要放到相机的父节点上
class CameraMove : public IComponent
{
    float m_moveSpeed = 5.0f;
    float m_lookSpeed = 100.0f;

public:
    using IComponent::IComponent;
    
    std::pair<type_index, json> toJson() const override;

private:
    void start() override;
    void update() override;

    void handleInput();
};

}
