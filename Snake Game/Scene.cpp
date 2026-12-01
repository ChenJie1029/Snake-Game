#include "Scene.h"

void Scene::SpawnCollectible() {
	if (world.transforms.contains(collectibleId)) {
		return;
	}
	
	//生成随机数，随机位置

	//std::random_device rd; // 非确定性种子源
	//std::mt19937 gen(rd()); // Mersenne Twister 引擎
	//std::uniform_real_distribution<float> dist(0.0f, 800.0f);// 决定范围[)

	static std::mt19937 gen(std::random_device{}());

	std::vector<TransformComponent> freeCells;

	for (int y = 1; y <= 17; ++y) {
		for (int x = 1; x <= 23; ++x) {
			TransformComponent position{ x * 32.0f, y * 32.0f };

			bool occupied = false;

			for (const auto& [id, transform] : world.transforms) {
				if (transform.x == position.x && transform.y == position.y) {
					occupied = true;
					break;
				}
			}

			if (!occupied) {
				freeCells.push_back(position);
			}
		}
	}

	if (freeCells.empty()) {
		return;
	}

	std::uniform_int_distribution<std::size_t> dist(0, freeCells.size() - 1);

	collectibleId = world.CreateEntity("collectible", freeCells[dist(gen)]);
}

void Scene::Reset() {
	world.Clear();
	snakeBody.clear();
	previousTransforms.clear();

	score = 0;
	collectibleId = 0;

	// 蛇头
	playerId = world.CreateEntity("player", TransformComponent{ 96.0f, 256.0f });

	// 蛇身
	GrowSnake(TransformComponent{ 64.0f, 256.0f });

	// 蛇尾
	GrowSnake(TransformComponent{ 32.0f,256.0f });

	SpawnCollectible();
}

void Scene::GrowSnake(const TransformComponent& position) {
	int bodyId = world.CreateEntity("snakeBody", position);

	snakeBody.push_back(bodyId);
}

TransformComponent Scene::MoveSnake(float dx, float dy) {
	previousTransforms = world.transforms;

	// 移动前蛇尾的位置
	TransformComponent oldTail = world.transforms.at(snakeBody.empty() ? playerId : snakeBody.back());

	// 从蛇尾开始更新身体位置
	for (std::size_t i = snakeBody.size(); i > 1; --i) {
		world.transforms.at(snakeBody[i - 1]) = world.transforms.at(snakeBody[i - 2]);
	}

	// 第一节身体移动到蛇头原来的位置
	if (!snakeBody.empty()) {
		world.transforms.at(snakeBody[0]) = world.transforms.at(playerId);
	}

	// 移动蛇头
	TransformComponent& player = world.transforms.at(playerId);
	player.x += dx;
	player.y += dy;

	return oldTail;
}

bool Scene::SelfCollision(const SDL_FRect& playerBounds) {
	bool selfCollision = false;

	// 遍历所有蛇身
	for (int body : snakeBody) {
		const TransformComponent& bodyPosition = world.transforms.at(body);
		const SDL_FRect snakeBodyBounds{bodyPosition.x, bodyPosition.y, 32, 32};

		if (SDL_HasIntersectionF(&playerBounds, &snakeBodyBounds) == SDL_TRUE) {
			selfCollision = true;
			break;
		}
	}

	return selfCollision;
}