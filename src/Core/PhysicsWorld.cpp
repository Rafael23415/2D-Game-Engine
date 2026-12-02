#include "PhysicsWorld.h"

#include <box2d/box2d.h>

#include "Debug.h"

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
	// Physics World
	// ---------------------------------------------------------

	PhysicsWorld::PhysicsWorld(const Vector2D& gravity)
	{
		b2WorldDef worldDef = b2DefaultWorldDef();
		worldDef.gravity = { gravity.x, gravity.y };
		m_worldId = std::make_unique<WorldID_Impl>(b2CreateWorld(&worldDef));
	}

	PhysicsWorld::PhysicsWorld(PhysicsWorld&& other) noexcept
	{
		m_worldId = std::move(other.m_worldId);
	}

	PhysicsWorld& PhysicsWorld::operator=(PhysicsWorld&& other) noexcept
	{
		if (this != &other) {
			if (b2World_IsValid(m_worldId->m_id))
			{
				b2DestroyWorld(m_worldId->m_id);
			}

			m_worldId = std::move(other.m_worldId);
		}
		return *this;
	}

	PhysicsBody& PhysicsWorld::CreateActor()
	{
		m_physicBodies.push_back(std::make_shared<PhysicsBody>());

		return ;
	}

	void PhysicsWorld::WorldFixedUpdate(float timeStep) const
	{
		b2World_Step(m_worldId->m_id, timeStep, subStepCount);
	}

	PhysicsWorld::WorldID_Impl& PhysicsWorld::GetID() const
	{
		return *m_worldId;
	}
}
