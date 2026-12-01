#include "Background.h"

#include "Debug.h"

using namespace Math;

Background::Background(const std::string& name, const Math::Transform& transform) : Actor(name, transform)
{
}

Background::Background(const std::string& name, const Math::Vector2D& position, float rotation, const Math::Vector2D& scale) : Actor(name, position, rotation, scale)
{
}

void Background::Start()
{
    Actor::Start();
}

void Background::Update(double deltaTime)
{
    m_transform.position.y += 25 * deltaTime;
}

void Background::FixedUpdate(double deltaTime)
{
}
