
#ifndef UI_H
#define UI_H

#include<SDL.h>
#include "game.h"

const int CELL_SIZE = 40;          // 每个格子的像素
const int BOARD_SIZE_PX = BOARD_SIZE * CELL_SIZE; // 棋盘总像素
const int WINDOW_WIDTH = BOARD_SIZE_PX + 40;      // 窗口宽度
const int WINDOW_HEIGHT = BOARD_SIZE_PX + 40;     // 窗口高度
const int MARGIN = 20;             // 边缘留白



class UI {
private:

    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;


    // 简化文字
    void drawTextHint(const char* text, int x, int y);


public:
    // 构造函数：初始化
    UI();
    // 析构函数：释放SDL
    ~UI();

    // 绘制圆形
    void drawCircle(int centerX, int centerY, int radius, SDL_Color color);
    // 绘制实心圆
    void drawFilledCircle(int centerX, int centerY, int radius, SDL_Color color);

    //模式选择
    GameMode showModeSelection();

    // 更新
    void update(const Game& game);

    //鼠标点击
    SDL_Event getEvent(int& row, int& col);

    // 是否退出游戏
    bool isQuit(const SDL_Event& event);

    // 重置UI
    void reset();


};

#endif
