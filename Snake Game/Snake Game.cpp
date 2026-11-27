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

	return 0;
}
