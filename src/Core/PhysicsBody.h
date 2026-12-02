#pragma once

#include "PhysicsWorld.h"
#include "Transform.h"
#include "Vector2D.h"

namespace Engineering2D
{
	enum PhysicsBodyType
	{
		/// Zero mass, zero velocity, may be manually moved
		StaticBody,

		/// Zero mass, velocity set by user, moved by solver
		KinematicBody,

		/// Positive mass, velocity determined by forces, moved by solver
		DynamicBody,
	};

	class PhysicsBody
	{
	public:
		PhysicsBody(const PhysicsWorld& worldId, const PhysicsBodyType& bodyType, const Math::Transform& transform);
		~PhysicsBody() = default;

		PhysicsBody(const PhysicsBody&) = delete;
		PhysicsBody& operator=(const PhysicsBody&) = delete;
		PhysicsBody(PhysicsBody&& other) noexcept;
		PhysicsBody& operator=(PhysicsBody&& other) noexcept;

		void SetVelocity(const Math::Vector2D& velocity);

	private:
		struct BodyID_Impl;
		std::unique_ptr<BodyID_Impl> m_bodyId = nullptr;

		PhysicsBodyType m_bodyType = PhysicsBodyType::StaticBody;
	};
}
