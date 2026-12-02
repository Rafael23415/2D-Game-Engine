#include "PhysicsWorld.h"

#include <box2d/box2d.h>

namespace Engineering2D
{
	using namespace Math;

	// ---------------------------------------------------------
	// Physics World implementation
	// ---------------------------------------------------------

	struct PhysicsWorld::WorldID_Impl
	{
		b2WorldId m_id;

		WorldID_Impl(const b2WorldId& id) : m_id(id)
		{
		}

		~WorldID_Impl()
		{
			if(b2World_IsValid(m_id))
			{
				b2DestroyWorld(m_id);
			}
		}
	};

	// ---------------------------------------------------------
	// Physics Body implementation
	// ---------------------------------------------------------

	struct PhysicsBody::BodyID_Impl
	{
		b2BodyId m_id;

		BodyID_Impl(const b2BodyId& id) : m_id(id)
		{
		}

		~BodyID_Impl()
		{
			if (b2Body_IsValid(m_id))
			{
				b2DestroyBody(m_id);
			}
		}
	};

	// ---------------------------------------------------------
	// Physics World
	// ---------------------------------------------------------

	PhysicsWorld::PhysicsWorld(const Vector2D& gravity)
	{
		b2WorldDef worldDef = b2DefaultWorldDef();
		worldDef.gravity = { gravity.x, gravity.y };
		m_worldId = std::make_unique<WorldID_Impl>(b2CreateWorld(&worldDef));
	}

	PhysicsWorld::~PhysicsWorld()
	{
		
	}

	void PhysicsWorld::WorldStep(float timeStep)
	{
		b2World_Step(m_worldId->m_id, timeStep, subStepCount);
	}

	// ---------------------------------------------------------
	// Physics Body
	// ---------------------------------------------------------

	PhysicsBody::PhysicsBody(PhysicsBodyType bodyType)
	{
		b2BodyDef bodyDef = b2DefaultBodyDef();
		b2CreateBody();


	}
}
