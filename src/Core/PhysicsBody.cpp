#include "PhysicsBody.h"

#include <box2d/box2d.h>

#include "Debug.h"

namespace Engineering2D
{
	using namespace Math;

	PhysicsBody::PhysicsBody(uint64_t id) : m_id(id)
	{
	}

	const Transform PhysicsBody::GetTransform() const
	{
		auto transform = b2Body_GetTransform(b2LoadBodyId(m_id));
		const Transform bodyTransform { { transform.p.x, transform.p.y }, b2Rot_GetAngle({ transform.q.c, transform.q.s }) };

		return bodyTransform;
	}
	
	const uint64_t PhysicsBody::GetID() const
	{
		return m_id;
	}
}
