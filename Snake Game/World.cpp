#include "World.h"

int FindEntityIndex(const std::vector<Entity>& entities, int id) {
	int index = 0;

	for (const Entity& entity : entities) {
		if (entity.id == id) {
			return index;
		}
		++index;
	}

	return -1;
}

int World::CreateEntity(const std::string& name, TransformComponent transform) {
	const int id = nextId;
	++nextId;
	entities.push_back(Entity{ id, name });
	transforms.emplace(id, transform);
	return id;
}

bool World::DestroyEntity(int id) {
	const int index = FindEntityIndex(entities, id);
	if (index == -1) {
		return false;
	}

	entities.erase(entities.begin() + index);
	transforms.erase(id);
	velocities.erase(id);

	return true;
}

void World::Clear() {
	entities.clear();
	transforms.clear();
	velocities.clear();
}