#pragma once

#include <random>
#include <vector>
#include <SDL.h>

#include "World.h"

struct Scene {
	World world;

	int playerId = 0;
	int collectibleId = 0;
	int score = 0;

	std::vector<int> snakeBody;
	std::unordered_map<int, TransformComponent> previousTransforms;

	void Reset();
	void SpawnCollectible();
	void GrowSnake(const TransformComponent& position);

	TransformComponent MoveSnake(float dx, float dy); // 返回移动之前蛇尾的位置
	bool SelfCollision(const SDL_FRect& playerBounds); // 检测蛇头是否和蛇身接触
};
