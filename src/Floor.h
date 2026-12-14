#pragma once

#include "Actor.h"

using namespace Engineering2D;

class Floor : public Actor
{
public:
	Floor(const std::string& name, const Math::Transform& transform);

private:
	// Inherited via Actor
	void OnStart() override;
	void OnUpdate(float deltaTime) override;
	void OnFixedUpdate(float timeStep) override;
	void OnDestroy() override;
};