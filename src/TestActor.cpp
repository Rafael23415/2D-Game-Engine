#include "TestActor.h"

#include "Debug.h"

using namespace Math;

TestActor::TestActor(const std::string& name, const Transform& transform) : Actor(name, transform)
{
}

TestActor::TestActor(const std::string& name, Vector2D position, float rotation, Vector2D scale) : Actor(name, position, rotation, scale)
{
}

void TestActor::OnStart()
{
	m_attributes.transform = m_transform;
	m_attributes.type = Dynamic;
	
	CreateAnimation("idle", { 0 });
	CreateAnimation("attack", { 0, 3, 6 }, 0.25f);
	PlayAnimation("attack");
}

void TestActor::OnUpdate(float deltaTime)
{
}

void TestActor::OnFixedUpdate(float timeStep)
{
}

void TestActor::OnDestroy()
{
}
