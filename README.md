# Snake Game

基于 C++20、SDL2 和 SDL2_image 实现的经典贪吃蛇游戏。本项目以游戏开发与游戏引擎基础技术实践为目标，涵盖实体管理、游戏循环、碰撞检测、纹理渲染、资源管理和数据持久化。

![C++](https://img.shields.io/badge/C%2B%2B-20-00599C) ![SDL](https://img.shields.io/badge/SDL-2-009688) ![CMake](https://img.shields.io/badge/CMake-3.20%2B-064F8C) ![Platform](https://img.shields.io/badge/Platform-Windows-0078D4)

## 1. 项目功能

- 经典贪吃蛇玩法：键盘控制、随机食物生成、蛇身增长。
- 边界碰撞、自身碰撞与食物碰撞检测。
- 蛇头、蛇尾四方向纹理切换，蛇身独立渲染。
- 基于历史位置与当前位置的线性插值，实现平滑移动。
- 随食物收集逐步加速，设置最小移动间隔。
- 当前分数显示、最高分记录及本地文件保存。
- 游戏启动、死亡重置、手动重新开始及退出。

## 2. 游戏操作

| 按键 | 功能 |
| --- | --- |
| W | 向上移动 |
| A | 向左移动 |
| S | 向下移动 |
| D | 向右移动 |
| Space | 开始游戏 |
| R | 重置游戏 |
| Esc | 退出游戏 |

默认窗口大小为 800 × 600，逻辑网格大小为 32 × 32 像素。

## 3. 技术栈

| 技术 | 用途 |
| --- | --- |
| C++20 | 游戏逻辑与数据结构 |
| SDL2 | 窗口、输入、计时与二维渲染 |
| SDL2_image | PNG 图片加载 |
| STL | 实体与组件数据管理 |
| CMake | 构建配置与第三方依赖管理 |
| Visual Studio 2022 | 开发与调试 |
| Git / GitHub | 版本管理 |

## 4. 项目结构

```text
Snake-Game/
├── CMakeLists.txt
├── CMakePresets.json
├── README.md
└── Snake Game/
    ├── CMakeLists.txt
    ├── Snake Game.cpp       # 程序入口、游戏循环、输入与渲染
    ├── Snake Game.h
    ├── Scene.h / Scene.cpp # 场景管理与贪吃蛇规则
    ├── World.h / World.cpp # 实体与组件管理
    ├── MovementSystem.h / MovementSystem.cpp
    ├── FileIO.h / FileIO.cpp # 最高分文件读写
    └── assets/             # 游戏图片资源
```

## 5. 核心技术实现

### 5.1 轻量级 ECS 架构思想

项目使用实体 ID 标识游戏对象，并通过 World 管理实体与组件数据。Scene 负责游戏规则，包括场景重置、食物生成、蛇身增长及自身碰撞检测。

```mermaid
flowchart TD
    A[main / Game Loop] --> B[Scene]
    A --> C[SDL2 Rendering]
    A --> D[FileIO]
    B --> E[World]
    E --> F[Entity]
    E --> G[TransformComponent]
```

当前采用 ECS 思想组织代码，并非完整的通用 ECS 引擎；蛇的网格跟随逻辑由 Scene 实现，MovementSystem 为已有的基础系统模块。

### 5.2 游戏循环与插值渲染

使用 SDL 高精度计时器计算帧间时间，通过移动计时器控制离散的逻辑更新，并在每帧渲染时对历史位置与当前位置进行线性插值：

```text
renderPosition = previousPosition + (currentPosition - previousPosition) * alpha
alpha = clamp(moveTimer / moveInterval, 0, 1)
```

逻辑位置用于移动与碰撞检测，插值位置用于画面显示，从而减少逐格移动产生的视觉跳跃。

### 5.3 蛇身跟随与增长

蛇头由独立实体表示，其余节点通过有序容器管理。移动时后续节点跟随前一节点的历史位置；收集食物时在旧尾部位置添加一个实体。容器中的最后一个节点用于渲染蛇尾，因此增长时保持一个蛇头和一个蛇尾。

### 5.4 方向纹理与资源管理

蛇头根据实际位置变化选择方向纹理，蛇尾根据自身与相邻节点的相对位置独立选择方向纹理。图片在进入主循环前加载，在正常退出时释放，避免每帧重复加载纹理。

### 5.5 碰撞检测与数据持久化

使用矩形边界判断与 SDL 矩形相交检测实现游戏碰撞。通过独立的 FileIO 模块实现最高分读取和保存；公开源码在死亡结算时更新最高分。

## 6. 构建与运行

### 环境要求

- Windows，Visual Studio 2022（安装 C++ 桌面开发工作负载）
- CMake 3.20 或更高版本
- SDL2 与 SDL2_image 源码（SDL 2.x 兼容版本）
- Git（用于克隆仓库）

### 获取项目

```bash
git clone https://github.com/ChenJie1029/Snake-Game.git
cd Snake-Game
```

### 配置依赖

当前公开仓库通过 CMake FetchContent 引入本地 SDL2 和 SDL2_image 源码，并采用静态链接。请准备如下目录结构：

```text
Libraries/
├── SDL2/
└── SDL2_image/
```

将根目录 `CMakeLists.txt` 中的 `LIBRARIES_DIR` 修改为实际第三方库目录，例如：

```cmake
set(LIBRARIES_DIR "D:/Libraries")
```

### 配置图片资源

确认 `Snake Game/assets/` 包含 `apple.png`、`body.png` 以及 `head_*.png`、`tail_*.png` 四方向图片。

如果使用仍包含绝对资源路径的公开版本，请将 `Snake Game.cpp` 中的 `assetsPath` 修改为本机资源目录（保留末尾斜杠）。如果使用已经完成 `SDL_GetBasePath()` 资源路径改进的本地版本，请确保构建后 `assets` 文件夹位于可执行文件旁边。

### 编译运行

在 Visual Studio 2022 中打开仓库根目录，配置 CMake 并选择 `CMakeTarget` 作为启动目标；也可以在 Developer PowerShell 中执行：

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release --target CMakeTarget
& '.\build\Snake Game\Release\CMakeTarget.exe'
```

实际输出位置可能随 CMake 生成器和预设变化。首次构建需要编译第三方库。以上为构建配置对应的操作步骤，未进行独立环境构建验证。

## 7. 项目总结

本项目完成了从窗口初始化到游戏运行、资源释放和版本管理的基本开发闭环，重点实践了：

- C++ 类、函数、指针、数组与 STL 容器的综合应用。
- 多文件工程组织与 CMake 第三方库集成。
- 实体与组件分离的基本架构思想。
- 基于时间的游戏逻辑更新及插值渲染。
- 二维碰撞检测、方向纹理切换与资源生命周期管理。
- 文件读写、调试渲染和问题定位。

## 8. 项目状态与后续学习

**状态：基础功能完成，学习项目结项。**

当前版本保留现有主循环组织方式，不再进行大规模重构。第三方库自动获取、通用资源管理器、RAII 封装、输入与渲染系统拆分、固定步长追帧处理以及跨平台验证，可作为后续游戏开发项目的学习方向，而非本项目已实现的功能。

本项目是面向游戏引擎开发方向的基础实践，为后续模块化 2D 游戏框架、计算机图形学与渲染系统开发积累经验。

## 9. 项目地址

[GitHub — ChenJie1029/Snake-Game](https://github.com/ChenJie1029/Snake-Game)

