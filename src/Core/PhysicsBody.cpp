#include "PhysicsBody.h"

namespace Engineering2D
{
	using namespace Math;

	PhysicsBody::PhysicsBody(uint64_t id) : m_id(id)
	{
	}

	const uint64_t PhysicsBody::GetID() const
	{
		return m_id;
	}
}
