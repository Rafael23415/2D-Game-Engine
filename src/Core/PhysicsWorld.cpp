#include "PhysicsWorld.h"

#include <box2d/box2d.h>

#include "Debug.h"

namespace Engineering2D
{
	using namespace Math;

	PhysicsWorld::PhysicsWorld(const Vector2D& gravity)
	{
		b2WorldDef worldDef = b2DefaultWorldDef();
		worldDef.gravity = { gravity.x, gravity.y };
		
		m_id = b2StoreWorldId(b2CreateWorld(&worldDef));
	}

	PhysicsWorld::~PhysicsWorld()
	{
		for (auto it = m_bodies.end() - 1; it != m_bodies.begin(); --it)
		{
			b2DestroyBody(b2LoadBodyId((*it)->GetID()));
		}
		
		b2DestroyWorld(b2LoadWorldId(m_id));
	}
	
	PhysicsWorld::PhysicsWorld(PhysicsWorld&& other) noexcept
	{
		if (this != &other)
		{
			auto worldID = b2LoadWorldId(m_id);
			if (b2World_IsValid(worldID))
			{
				b2DestroyWorld(worldID);
			}
			
			m_id = other.m_id;
			other.m_id = 0;
		}
	}

	PhysicsWorld& PhysicsWorld::operator=(PhysicsWorld&& other) noexcept
	{
		if (this != &other)
		{
			auto worldID = b2LoadWorldId(m_id);
			if (b2World_IsValid(worldID))
			{
				b2DestroyWorld(worldID);
			}
			
			m_id = other.m_id;
			other.m_id = 0;
		}
		
		return *this;
	}

	std::shared_ptr<PhysicsBody> PhysicsWorld::CreateBody(const PhysicsAttributes& attributes)
	{
		b2BodyDef bodyDef = b2DefaultBodyDef();
		bodyDef.type = static_cast<b2BodyType>(attributes.type);
		bodyDef.position = { attributes.transform.position.x, attributes.transform.position.y };
		bodyDef.rotation = b2MakeRot(attributes.transform.rotation);
		bodyDef.linearVelocity = { attributes.linearVelocity.x, attributes.linearVelocity.y };
		bodyDef.gravityScale = attributes.gravityScale;
		bodyDef.isBullet = attributes.isBullet;
		bodyDef.isEnabled = attributes.isEnabled;
		bodyDef.motionLocks.angularZ = attributes.lockRotation;
		bodyDef.motionLocks.linearX = attributes.lockVelocityX;
		bodyDef.motionLocks.linearY = attributes.lockVelocityY;
		
		PhysicsBody body { b2StoreBodyId(b2CreateBody(b2LoadWorldId(m_id), &bodyDef)) };
		
		if (!b2Body_IsValid(b2LoadBodyId(body.GetID())))
		{
			Debug::LogError("Failed to create a physics body");
			return nullptr;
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
		b2ShapeId shapeId = b2CreatePolygonShape(b2LoadBodyId(body.GetID()), &shapeDef, &box);
		
		if (!b2Shape_IsValid(shapeId))
		{
			Debug::LogError("Failed to create a physics shape");
			return nullptr;
		}
		
		m_bodies.push_back(std::make_shared<PhysicsBody>(body));
		
		return m_bodies.back();
	}

	void PhysicsWorld::WorldFixedUpdate(float timeStep) const
	{
		b2World_Step(b2LoadWorldId(m_id), timeStep, m_subStepCount);
	}
}
