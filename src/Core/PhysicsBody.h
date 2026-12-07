#pragma once

#include <cstdint>

#include "Transform.h"
#include "Vector2D.h"

namespace Engineering2D
{
	enum PhysicsBodyType
	{
		/// Zero mass, zero velocity, may be manually moved
		Static = 0,

		/// Zero mass, velocity set by user, moved by solver
		Kinematic,

		/// Positive mass, velocity determined by forces, moved by solver
		Dynamic,
	};
	
	struct PhysicsAttributes
	{
		PhysicsBodyType type { Static };
		Math::Transform transform;
		Math::Vector2D linearVelocity;
		float gravityScale { 1.0f };
		float friction { 0.2f };
		float bounciness { 0.2f };
		bool isBullet { false };
		bool isEnabled { true };
		bool lockRotation { true };
		bool lockVelocityX { false };
		bool lockVelocityY { false };
		float mass { 1.0f };
		uint16_t filterCategory { 0 };
		uint16_t filterMask { 0 };
		uint16_t groupIndex { 0 };
	};
	
	class PhysicsBody
	{
	public:
		PhysicsBody(uint64_t id);
		~PhysicsBody() = default;

		const Math::Transform& GetTransform() const;
		const uint64_t GetID() const;
		
	private:
		uint64_t m_id = 0;
	};
}
