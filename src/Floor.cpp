#include "Floor.h"

Floor::Floor(const std::string& name, const Math::Transform& transform) : Actor(name, transform)
{
}

void Floor::OnStart()
{
	m_attributes.type = Static;
}

void Floor::OnUpdate(float deltaTime)
{
}

void Floor::OnFixedUpdate(float timeStep)
{
}

void Floor::OnDestroy()
{
}
