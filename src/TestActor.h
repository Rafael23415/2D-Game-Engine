#pragma once

#include <string>

#include "Actor.h"

using namespace Engineering2D;

class TestActor : public Actor
{

public:
	TestActor(std::string name, Math::Transform transform);
	TestActor(std::string name, Math::Vector2D position = Math::Vector2D::zero(), float rotation = 0.0f, Math::Vector2D scale = Math::Vector2D::one());

	// Inherited via Actor
	void Start() override;
	void Update(double deltaTime) override;
	void FixedUpdate(double deltaTime) override;
	void Destroy() override;
};
