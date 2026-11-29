#include "MovementSystem.h"

void MovementSystem::Update(World& world, float deltaTime) {
	for (const Entity& entity : world.entities) {
		if (world.velocities.contains(entity.id)) {
			TransformComponent& transform = world.transforms.at(entity.id);
			const VelocityComponent& velocity = world.velocities.at(entity.id);
			transform.x += velocity.x * deltaTime;
			transform.y += velocity.y * deltaTime;
		}
	}
}