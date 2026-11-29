#pragma once

#include <string>
#include <unordered_map>
#include <vector>
#include <unordered_map>

struct Entity {
	int id = 0;
	std::string name;
};

struct TransformComponent {
	float x = 0.0f;
	float y = 0.0f;
};

struct VelocityComponent {
	float x = 0.0f;
	float y = 0.0f;
};

struct World {
	int nextId = 1;
	std::vector<Entity> entities;
	std::unordered_map<int, TransformComponent> transforms;
	std::unordered_map<int, VelocityComponent> velocities;

	int CreateEntity(const std::string& name, TransformComponent transform);
	bool DestroyEntity(int id);
	void Clear();
};
