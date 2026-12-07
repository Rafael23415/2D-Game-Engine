#include "TestActor.h"

#include <__msvc_ranges_to.hpp>

#include "Debug.h"

using namespace Math;

TestActor::TestActor(const std::string& name, const Transform& transform) : Actor(name, transform)
{
}

TestActor::TestActor(const std::string& name, Vector2D position, float rotation, Vector2D scale) : Actor(name, position, rotation, scale)
{
}

void TestActor::Start()
{
	m_attributes.transform = m_transform;
	m_attributes.type = Dynamic;
	m_attributes.gravityScale = 0;
	
	CreateAnimation("idle", { 0 });
	CreateAnimation("attack", { 0, 3, 6 }, 0.25f);
	PlayAnimation("attack");
}

void TestActor::Update(float deltaTime)
{
	Actor::Update(deltaTime);
}

void TestActor::FixedUpdate(float timeStep)
{
}

void TestActor::Destroy()
{
	Actor::Destroy();
}
