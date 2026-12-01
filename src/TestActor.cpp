#include "TestActor.h"

#include "Debug.h"

using namespace Math;

TestActor::TestActor(std::string name, Transform transform) : Actor(name, transform)
{
}

TestActor::TestActor(std::string name, Vector2D position, float rotation, Vector2D scale) : Actor(name, position, rotation, scale)
{
}

void TestActor::Start()
{
	m_hasAnimator = true;
	
	Actor::Start();
	
	CreateAnimation("idle", { 0 });
	CreateAnimation("attack", { 0, 3, 6 }, 1.0f);
	PlayAnimation("attack");
}

void TestActor::Update(double deltaTime)
{
	Actor::Update(deltaTime);
}

void TestActor::FixedUpdate(double deltaTime)
{
}

void TestActor::Destroy()
{
	Actor::Destroy();
}
