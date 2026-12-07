#pragma once

#include <memory>
#include <vector>

#include "Vector2D.h"
#include "PhysicsBody.h"
#include "Actor.h"

namespace Engineering2D
{
	/**
	 * 
	 */
	class PhysicsWorld
	{
	public:
		PhysicsWorld(const Math::Vector2D& gravity = { 0.0f, -9.8f });
		~PhysicsWorld() = default;
		// 1 m = 32 pixels
		PhysicsWorld(const PhysicsWorld&) = delete;
		PhysicsWorld& operator=(const PhysicsWorld&) = delete;
		PhysicsWorld(PhysicsWorld&& other) noexcept;
		PhysicsWorld& operator=(PhysicsWorld&& other) noexcept;

		std::shared_ptr<PhysicsBody> CreateBody(const PhysicsAttributes& attributes);

		void WorldFixedUpdate(float timeStep) const;

	private:
		uint32_t m_id = 0;
		int m_subStepCount = 4;
		
		std::vector<std::shared_ptr<PhysicsBody>> m_bodies;
	};
}
