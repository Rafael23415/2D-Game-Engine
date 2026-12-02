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
		b2WorldId m_id = b2_nullWorldId;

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

	void PhysicsWorld::CreateBody(PhysicsAttributes& attributes)
	{
		b2BodyDef bodyDef = b2DefaultBodyDef();
		bodyDef.type = static_cast<b2BodyType>(attributes.type);
		bodyDef.position = { attributes.transform.position.x, attributes.transform.position.y };
		bodyDef.rotation = b2MakeRot(attributes.transform.rotation);
		bodyDef.linearVelocity = { attributes.linearVelocity.x, attributes.linearVelocity.y };
		bodyDef.gravityScale = attributes.gravityScale;
		bodyDef.isBullet = attributes.isBullet;
		bodyDef.isEnabled = attributes.isEnabled;
		
		b2BodyId body = b2CreateBody(m_worldId->m_id, &bodyDef);
		
		if (!b2Body_IsValid(body))
		{
			Debug::LogError("Failed to create a physics body");
			return;
		}
		
		b2SurfaceMaterial material = b2DefaultSurfaceMaterial();
		material.friction = attributes.friction;
		material.restitution = attributes.bounciness;
		
		b2ShapeDef shapeDef = b2DefaultShapeDef();
		shapeDef.density = attributes.mass;
		shapeDef.material = material;
		shapeDef.filter.categoryBits = attributes.filterCategory;
		shapeDef.filter.maskBits = attributes.filterMask;
		shapeDef.filter.groupIndex = attributes.groupIndex;
		
		b2Polygon box = b2MakeBox(0.5f, 0.5f);
		b2ShapeId shapeId = b2CreatePolygonShape(body, &shapeDef, &box);
		
		if (!b2Shape_IsValid(shapeId))
		{
			Debug::LogError("Failed to create a physics shape");
			return;
		}
	}

	void PhysicsWorld::WorldFixedUpdate(float timeStep) const
	{
		b2World_Step(m_worldId->m_id, timeStep, subStepCount);
	}
}
