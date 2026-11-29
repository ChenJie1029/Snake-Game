#include "Snake Game.h"

int main() {
	// 初始化SDL
	SDL_SetMainReady();
	if (SDL_Init(SDL_INIT_VIDEO) != 0) { //初始化
		std::cerr << SDL_GetError() << '\n';
		return 1;
	}

	// 创建窗口
	SDL_Window* window = SDL_CreateWindow("Snake Game", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 800, 600, SDL_WINDOW_SHOWN);
	if (window == nullptr) {
		std::cerr << SDL_GetError() << '\n';
		SDL_Quit();
		return 1;
	}

	// 为窗口创建绘制器  创建一个渲染环境renderer
	SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, 0);
	if (renderer == nullptr) {
		std::cerr << SDL_GetError() << '\n';
		SDL_DestroyWindow(window);
		SDL_Quit();
		return 1;
	}

	// 创建世界和两个实体
	Scene scene; // 创建场景对象
	scene.Reset();
	World& world = scene.world;

	const float blockSize = 32.0f;
	SDL_SetWindowTitle(window, "Snake Game | Score: 0");

	MovementSystem movementSystem;
	const float moveSpeed = 200.0f;

	const Uint64 performanceFrequency = SDL_GetPerformanceFrequency();
	Uint64 previousCounter = SDL_GetPerformanceCounter();

	// 逐帧处理事件并绘制
	bool running = true;
	while (running) {
		SDL_Event event{};

		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_QUIT || (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE)) {
				running = false;
			}
			else if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_r && event.key.repeat == 0) {
				scene.Reset();
				SDL_SetWindowTitle(window, "Snake Game | Score: 0");
			}
		}

		if (!running) {
			break;
		}

		const Uint64 currentCounter = SDL_GetPerformanceCounter();
		const float deltaTime = static_cast<float>(currentCounter - previousCounter) / static_cast<float>(performanceFrequency);
		previousCounter = currentCounter;

		const Uint8* keyboardState = SDL_GetKeyboardState(nullptr);
		float directionX = 0.0f;
		float directionY = 0.0f;

		if (keyboardState[SDL_SCANCODE_W]) {
			directionY -= 1.0f;
		}
		if (keyboardState[SDL_SCANCODE_S]) {
			directionY += 1.0f;
		}
		if (keyboardState[SDL_SCANCODE_A]) {
			directionX -= 1.0f;
		}
		if (keyboardState[SDL_SCANCODE_D]) {
			directionX += 1.0f;
		}

		const float length = std::sqrt(directionX * directionX + directionY * directionY);
		if (length > 0.0f) {
			directionX /= length;
			directionY /= length;
		}

		VelocityComponent& velocity = world.velocities.at(scene.playerId);
		velocity.x = directionX * moveSpeed;
		velocity.y = directionY * moveSpeed;

		movementSystem.Update(world, deltaTime);

		const SDL_FRect windowBounds{ 0.0f, 0.0f, 800, 600 };

		const TransformComponent& player = world.transforms.at(scene.playerId);
		const SDL_FRect playerBounds{ player.x, player.y, blockSize, blockSize };

		if (playerBounds.x <= 0.0f || playerBounds.y <= 0.0f || playerBounds.x + playerBounds.w >= windowBounds.w || playerBounds.y + playerBounds.h >= windowBounds.h) {
			scene.Reset();
			const std::string title = "Snake Game | Score: " + std::to_string(scene.score);
			SDL_SetWindowTitle(window, title.c_str());
			continue;
		}

		if (world.transforms.contains(scene.collectibleId)) {
			const TransformComponent& collectible = world.transforms.at(scene.collectibleId);
			const SDL_FRect collectibleBounds{ collectible.x, collectible.y, blockSize, blockSize };

			if (SDL_HasIntersectionF(&playerBounds, &collectibleBounds) == SDL_TRUE) {
				const bool collected = world.DestroyEntity(scene.collectibleId);

				if (collected) {
					scene.score++;
					scene.SpawnCollectible();
					const std::string title = "Snake Game | Score: " + std::to_string(scene.score);
					SDL_SetWindowTitle(window, title.c_str());
				}
			}
		}

		SDL_SetRenderDrawColor(renderer, 25, 25, 35, 255);
		SDL_RenderClear(renderer);
		SDL_SetRenderDrawColor(renderer, 240, 200, 80, 255);

		for (const Entity& entity : world.entities) {
			const TransformComponent& transform = world.transforms.at(entity.id);
			const SDL_FRect rectangle{ transform.x, transform.y, blockSize, blockSize };
			SDL_RenderFillRectF(renderer, &rectangle);
		}

		SDL_RenderPresent(renderer);
		SDL_Delay(16);
	}

	// 释放资源并退出
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();

	return 0;
}
