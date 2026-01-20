# 五子棋（Gomoku）

本项目是一个基于 C++ 和 SDL2 的五子棋游戏，支持人机对战（PVE）和双人对战（PVP）两种模式。

## 功能简介

- 支持 PVE（人机对战）和 PVP（双人对战）模式
- 简洁的图形界面（基于 SDL2）
- 棋盘状态实时刷新
- 胜负判断与平局判定
- 支持重新开始和退出

## 目录结构
五子棋/ ├── main.cpp         # 程序入口 ├── board.h/.cpp     # 棋盘数据结构与操作 ├── game.h/.cpp      # 游戏主逻辑 ├── ui.h/.cpp        # 图形界面与用户交互 ├── ai.h/.cpp        # AI 逻辑 ├── ...


## 编译与运行

### 依赖

- C++14 或以上编译器
- [SDL2](https://www.libsdl.org/) 库

### 编译方法（以 Windows + Visual Studio 为例）

1. 安装 SDL2，并配置好 include/lib 路径。
2. 用 Visual Studio 2022 打开 `五子棋.sln` 或 `.vcxproj` 工程文件。
3. 编译并运行。

### 命令行编译（如使用 g++）
