#include "Snake Game.h"

int main() {
	// 初始化SDL
	SDL_SetMainReady();
	if (SDL_Init(SDL_INIT_VIDEO) != 0) { //初始化
		std::cerr << SDL_GetError() << '\n';
		return 1;
	}

	// 初始化PNG图片支持
	if ((IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG) == 0) {
		std::cerr << IMG_GetError() << '\n';
		SDL_Quit();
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

	// 统一定义一个资源目录
	char* basePath = SDL_GetBasePath();

	if (basePath == nullptr) {
		std::cerr << SDL_GetError() << '\n';

		SDL_DestroyRenderer(renderer);
		SDL_DestroyWindow(window);
		IMG_Quit();
		SDL_Quit();

		return 1;
	}

	const std::string assetsPath = std::string(basePath) + "assets/";

	SDL_free(basePath);

	// 加载收集物图片
	SDL_Texture* appleTexture = IMG_LoadTexture(renderer, (assetsPath + "apple.png").c_str());

	if (appleTexture == nullptr) {
		std::cerr << IMG_GetError() << '\n';

		SDL_DestroyRenderer(renderer);
		SDL_DestroyWindow(window);
		IMG_Quit();
		SDL_Quit();

		return 1;
	}

	// 蛇头的图片
	SDL_Texture* headTextures[4]{};
	const char* headPaths[4] = {"head_up.png", "head_down.png", "head_left.png", "head_right.png"};

	// 蛇尾的图片
	SDL_Texture* tailTextures[4]{};
	const char* tailPaths[4] = { "tail_up.png", "tail_down.png", "tail_left.png", "tail_right.png" };

	// 蛇身的图片
	SDL_Texture* bodyTexture = IMG_LoadTexture(renderer, (assetsPath + "body.png").c_str());

	for (int i = 0; i < 4; ++i) {
		std::string path = assetsPath + headPaths[i];

		headTextures[i] = IMG_LoadTexture(renderer, path.c_str());

		if (headTextures[i] == nullptr) {
			std::cerr << "Failed to load: " << path << '\n';
			std::cerr << IMG_GetError() << '\n';

			SDL_DestroyRenderer(renderer);
			SDL_DestroyWindow(window);
			IMG_Quit();
			SDL_Quit();

			return 1;
		}
	}

	for (int i = 0; i < 4; ++i) {
		std::string path = assetsPath + tailPaths[i];

		tailTextures[i] = IMG_LoadTexture(renderer, path.c_str());

		if (tailTextures[i] == nullptr) {
			std::cerr << "Failed to load: " << path << '\n';
			std::cerr << IMG_GetError() << '\n';

			SDL_DestroyRenderer(renderer);
			SDL_DestroyWindow(window);
			IMG_Quit();
			SDL_Quit();

			return 1;
		}
	}

	// 创建世界和两个实体
	Scene scene; // 创建场景对象
	scene.Reset();
	World& world = scene.world;

	const float blockSize = 32.0f;
	SDL_SetWindowTitle(window, "Snake Game | Press SPACE to Start");

	float moveInterval = 0.15f;
	float moveTimer = 0.0f;

	float directionX = 1.0f;
	float directionY = 0.0f;

	const Uint64 performanceFrequency = SDL_GetPerformanceFrequency();
	Uint64 previousCounter = SDL_GetPerformanceCounter();

	// 逐帧处理事件并绘制
	bool running = true;
	bool gameStarted = false;
	int headDirection = 3;
	int tailDirection = 2;
	int MaxScore = LoadHighScore();

	while (running) {
		SDL_Event event{};

		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_QUIT || (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE)) {
				running = false;
			}
			else if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_r && event.key.repeat == 0) {
				scene.Reset();
				gameStarted = false;
				directionX = 1.0f;
				directionY = 0.0f;
				moveTimer = 0.0f;

				headDirection = 3;
				tailDirection = 2;

				const std::string title = "Snake Game | Press SPACE to Start | High Score: " + std::to_string(MaxScore);
				SDL_SetWindowTitle(window, title.c_str());
			}

			if (event.type == SDL_KEYDOWN) {
				switch (event.key.keysym.sym) {
				case SDLK_w:
					if (directionY == 0.0f) {
						directionX = 0.0f;
						directionY = -1.0f;
					}
					break;

				case SDLK_s:
					if (directionY == 0.0f) {
						directionX = 0.0f;
						directionY = 1.0f;
					}
					break;

				case SDLK_a:
					if (directionX == 0.0f) {
						directionX = -1.0f;
						directionY = 0.0f;
					}
					break;

				case SDLK_d:
					if (directionX == 0.0f) {
						directionX = 1.0f;
						directionY = 0.0f;
					}
					break;

				case SDLK_SPACE:
					if (!gameStarted) {
						gameStarted = true;
						moveTimer = 0.0f;
						const std::string title = "Snake Game | Score: 0 | High Score: " + std::to_string(MaxScore);
						SDL_SetWindowTitle(window, title.c_str());
					}
					break;

				}
			}
		}

		if (!running) {
			break;
		}

		const Uint64 currentCounter = SDL_GetPerformanceCounter();
		const float deltaTime = static_cast<float>(currentCounter - previousCounter) / static_cast<float>(performanceFrequency);
		previousCounter = currentCounter;

		if (gameStarted) {
			moveTimer += deltaTime;
		}

		if (gameStarted && moveTimer >= moveInterval) {
			moveTimer -= moveInterval;

			const TransformComponent oldTail = scene.MoveSnake(directionX * blockSize, directionY * blockSize);

			const SDL_FRect windowBounds{ 0.0f, 0.0f, 800, 600 };

			const TransformComponent& player = world.transforms.at(scene.playerId);
			SDL_FRect playerBounds{ player.x, player.y, blockSize, blockSize };

			if (playerBounds.x <= 0.0f || playerBounds.y <= 0.0f || playerBounds.x + playerBounds.w >= windowBounds.w || playerBounds.y + playerBounds.h >= windowBounds.h) {
				if (scene.score >= MaxScore) {
					MaxScore = scene.score;
					SaveHighScore(MaxScore);
				}

				scene.Reset();
				gameStarted = false;

				directionX = 1.0f;
				directionY = 0.0f;
				moveTimer = 0.0f;

				headDirection = 3;
				tailDirection = 2;

				const std::string title = "Snake Game | Press SPACE to Start | High Score: " + std::to_string(MaxScore);
				SDL_SetWindowTitle(window, title.c_str());

				continue;
			}

			if (scene.SelfCollision(playerBounds)) {
				if (scene.score >= MaxScore) {
					MaxScore = scene.score;
					SaveHighScore(MaxScore);
				}

				scene.Reset();
				gameStarted = false;

				directionX = 1.0f;
				directionY = 0.0f;
				moveTimer = 0.0f;

				headDirection = 3;
				tailDirection = 2;

				const std::string title = "Snake Game | Press SPACE to Start | High Score: " + std::to_string(MaxScore);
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
						scene.GrowSnake(oldTail);
						moveInterval = std::max(0.05f, moveInterval - 0.001f);
						scene.SpawnCollectible();
						const std::string title = "Snake Game | Score: " + std::to_string(scene.score) + " | High Score: " + std::to_string(MaxScore);
						SDL_SetWindowTitle(window, title.c_str());
					}
				}
			}

		}

		SDL_SetRenderDrawColor(renderer, 25, 25, 35, 255);
		SDL_RenderClear(renderer);
		SDL_SetRenderDrawColor(renderer, 240, 200, 80, 255);

		const float alpha = std::clamp(moveTimer / moveInterval, 0.0f, 1.0f);
		for (const Entity& entity : world.entities) {
			const TransformComponent& current = world.transforms.at(entity.id);

			float renderX = current.x;
			float renderY = current.y;

			if (scene.previousTransforms.contains(entity.id)) {
				const TransformComponent& previous = scene.previousTransforms.at(entity.id);
				renderX = previous.x + (current.x - previous.x) * alpha;
				renderY = previous.y + (current.y - previous.y) * alpha;

				if (entity.id == scene.playerId) {
					float dx = current.x - previous.x;
					float dy = current.y - previous.y;

					if (dx > 0) {
						headDirection = 3;
					}
					else if (dx < 0) {
						headDirection = 2;
					}
					else if (dy < 0) {
						headDirection = 0;
					}
					else if (dy > 0) {
						headDirection = 1;
					}
				}
			}

			const SDL_FRect rectangle{ renderX, renderY, blockSize, blockSize };

			if (entity.id == scene.collectibleId) {
				SDL_RenderCopyF(renderer, appleTexture, nullptr, &rectangle);
			}
			else if (entity.id == scene.playerId) {
				SDL_RenderCopyF(renderer, headTextures[headDirection], nullptr, &rectangle);
			}
			else if (!scene.snakeBody.empty() && entity.id == scene.snakeBody.back()) {
				if (scene.snakeBody.size() >= 2) {
					int beforeTailId = scene.snakeBody[scene.snakeBody.size() - 2];
					const TransformComponent& beforeTail = world.transforms.at(beforeTailId);

					float dx = current.x - beforeTail.x;
					float dy = current.y - beforeTail.y;

					if (dx > 0) {
						tailDirection = 3;
					}
					else if (dx < 0) {
						tailDirection = 2;
					}
					else if (dy < 0) {
						tailDirection = 0;
					}
					else if (dy > 0) {
						tailDirection = 1;
					}
				}

				SDL_RenderCopyF(renderer, tailTextures[tailDirection], nullptr, &rectangle);
			}
			else {
				SDL_RenderCopyF(renderer, bodyTexture, nullptr, &rectangle);
			}
		}

		SDL_RenderPresent(renderer);
		SDL_Delay(16);
	}

	// 释放资源并退出
	SDL_DestroyTexture(appleTexture);
	SDL_DestroyTexture(bodyTexture);
	for (int i = 0; i < 4; ++i) {
		SDL_DestroyTexture(headTextures[i]);
		SDL_DestroyTexture(tailTextures[i]);
	}

	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);

	IMG_Quit();
	SDL_Quit();

	return 0;
}
