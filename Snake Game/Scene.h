#pragma once

#include <random>

#include "World.h"

struct Scene {
	World world;
	int playerId = 0;
	int collectibleId = 0;
	int score = 0;

	void Reset();
	void SpawnCollectible();
};
