#pragma once

#include <memory>
#include <vector>

#include "Vector2D.h"
#include "PhysicsBody.h"

namespace Engineering2D
{
	class PhysicsWorld
	{
	private:
		struct WorldID_Impl;
		std::unique_ptr<WorldID_Impl> m_worldId = nullptr;

		int subStepCount = 4;

	public:
		PhysicsWorld(const Math::Vector2D& gravity = { 0.0f, 9.8f });
		~PhysicsWorld() = default;
		// 1 m = 32 pixels
		PhysicsWorld(const PhysicsWorld&) = delete;
		PhysicsWorld& operator=(const PhysicsWorld&) = delete;
		PhysicsWorld(PhysicsWorld&& other) noexcept;
		PhysicsWorld& operator=(PhysicsWorld&& other) noexcept;

		void CreateBody(PhysicsAttributes& attributes);

		void WorldFixedUpdate(float timeStep) const;
	};
}
