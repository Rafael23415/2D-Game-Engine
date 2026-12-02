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

		std::vector<std::shared_ptr<PhysicsBody>> m_physicBodies;

	public:
		PhysicsWorld(const Math::Vector2D& gravity = { 0.0f, 9.8f });
		~PhysicsWorld() = default;
		
		PhysicsWorld(const PhysicsWorld&) = delete;
		PhysicsWorld& operator=(const PhysicsWorld&) = delete;
		PhysicsWorld(PhysicsWorld&& other) noexcept;
		PhysicsWorld& operator=(PhysicsWorld&& other) noexcept;

		PhysicsBody& CreateActor();

		void WorldFixedUpdate(float timeStep) const;
		WorldID_Impl& GetID() const;
	};
}
