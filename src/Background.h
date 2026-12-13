#pragma once

#include "Actor.h"

using namespace Engineering2D;

class Background : public Actor
{
public:
    Background(const std::string& name, const Math::Transform& transform);
    Background(const std::string& name, const Math::Vector2D& position, float rotation, const Math::Vector2D& scale);
    
    void OnStart() override;
    void OnUpdate(float deltaTime) override;
    void OnFixedUpdate(float timeStep) override;
    void OnDestroy() override;
};
