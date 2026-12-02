#pragma once

#include <memory>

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

	class PhysicsWorld
	{
	public:
		PhysicsWorld(const Math::Vector2D& gravity = { 0.0f, 9.8f });
		~PhysicsWorld();
		
		void WorldStep(float timeStep);

	private:
		struct WorldID_Impl;
		std::unique_ptr<WorldID_Impl> m_worldId;

		int subStepCount = 4;
	};

	class PhysicsBody
	{
	public:
		PhysicsBody(PhysicsBodyType bodyType);
		~PhysicsBody();

	private:
		struct BodyID_Impl;
		std::unique_ptr<BodyID_Impl> m_bodyId;
	};
}
