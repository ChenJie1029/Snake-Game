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
	static std::uniform_real_distribution<float> distW(0.0f, 800.0f);
	static std::uniform_real_distribution<float> distH(0.0f, 600.0f);

	TransformComponent position{ distW(gen), distH(gen) };

	collectibleId = world.CreateEntity("collectible", position);
}

void Scene::Reset() {
	world.Clear();
	score = 0;

	playerId = world.CreateEntity("player", TransformComponent{ 80.0f, 240.0f });
	world.velocities.emplace(playerId, VelocityComponent{});

	SpawnCollectible();
}