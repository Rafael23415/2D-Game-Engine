#include "PhysicsBody.h"

#include <box2d/box2d.h>

#include "Debug.h"

namespace Engineering2D
{
	using namespace Math;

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
	// Physics Body
	// ---------------------------------------------------------

	PhysicsBody::PhysicsBody(const PhysicsWorld& worldId, const PhysicsBodyType& bodyType, const Transform& transform) : m_bodyType(bodyType)
	{
		b2BodyDef bodyDef = b2DefaultBodyDef();
		bodyDef.position = { transform.position.x, transform.position.y };
		bodyDef.rotation = b2MakeRot(transform.rotation);

		switch (m_bodyType)
		{
		case StaticBody:
			bodyDef.type = b2_staticBody;
			break;
		case KinematicBody:
			bodyDef.type = b2_kinematicBody;
			break;
		case DynamicBody:
			bodyDef.type = b2_dynamicBody;
			break;
		default:
			Debug::LogWarning("Incorrect Body Type passed");
		}

		m_bodyId = std::make_unique<BodyID_Impl>(b2CreateBody(worldId.GetID().m_id, &bodyDef));
	}

	PhysicsBody::PhysicsBody(PhysicsBody&& other) noexcept
	{
		m_bodyId = std::move(other.m_bodyId);
		m_bodyType = other.m_bodyType;
	}

	PhysicsBody& PhysicsBody::operator=(PhysicsBody&& other) noexcept
	{
		if (this != &other) {
			if (b2Body_IsValid(m_bodyId->m_id))
			{
				b2DestroyBody(m_bodyId->m_id);
			}

			m_bodyId = std::move(other.m_bodyId);
			m_bodyType = other.m_bodyType;
		}
		return *this;
	}

	void PhysicsBody::SetVelocity(const Vector2D& velocity)
	{
		if (m_bodyType == PhysicsBodyType::KinematicBody)
		{
			b2Body_SetLinearVelocity(m_bodyId->m_id, { velocity.x, velocity.y });
		}
		else
		{
			Debug::LogWarning("Wrong body type for setting velocity");
		}
	}
}