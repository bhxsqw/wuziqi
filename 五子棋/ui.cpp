#include "ui.h"
#include "game.h"
#include "board.h"
#include<iostream>
#include <SDL_ttf.h>
#include<SDL.h>

const SDL_Color COLOR_BLACK = { 0, 0, 0, 255 };
const SDL_Color COLOR_WHITE = { 255, 255, 255, 255 };
const SDL_Color COLOR_GRAY = { 200, 200, 200, 255 };
const SDL_Color COLOR_RED = { 255, 0, 0, 255 };
const SDL_Color COLOR_GREEN = { 0, 255, 0, 255 };
const SDL_Color COLOR_PINK = { 255, 192, 203, 255 };

UI::UI(){

    // 初始化SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cerr << "SDL初始化失败: " << SDL_GetError() << std::endl;
        return;
    }

    // 初始化TTF
    if (TTF_Init() < 0) {
        std::cerr << "TTF初始化失败: " <<TTF_GetError<<  std::endl;
        SDL_Quit();
        return;
    }

    //创建窗口
    window = SDL_CreateWindow(
        "五子棋",
        SDL_WINDOWPOS_CENTERED, //x坐标居中
        SDL_WINDOWPOS_CENTERED, //y坐标居中
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        SDL_WINDOW_SHOWN   //创建后立即显示
    );

    if (!window) {
        std::cerr << "window failed " << SDL_GetError() << std::endl;
        TTF_Quit();
        SDL_Quit();
        return;
    }

    //渲染器
    renderer = SDL_CreateRenderer(
        window,
        -1,     //自动选择
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC   //硬件加速|垂直同步
    );

    if (!renderer) {
        std::cerr << "renderer failed" << SDL_GetError() << std::endl;
        TTF_Quit();
        SDL_Quit();
        return;
    }
    
}

UI::~UI(){
    
    if (renderer) {
        SDL_DestroyRenderer(renderer);
    }
    if (window) {
        SDL_DestroyWindow(window);
    }
    TTF_Quit();
    SDL_Quit();
}

//画圆(空心圆作为棋子的轮廓)
void UI::drawCircle(int centerX, int centerY, int radius, SDL_Color color) {
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    for (int w = 0; w < radius * 2; w++) {
        for (int h = 0; h < radius * 2; h++) {

            //计算相对圆心的距离
            int dx = radius - w;
            int dy = radius - h;

            if (abs(dx * dx + dy * dy - radius * radius) < 30) {
                SDL_RenderDrawPoint(renderer, centerX + dx, centerY + dy);
            }
        }
    }
}

//实心圆作为棋子
void UI::drawFilledCircle(int centerX, int centerY, int radius, SDL_Color color) {
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    for (int w = 0; w < radius * 2; w++) {
        for (int h = 0; h < radius * 2; h++) {
            int dx = radius - w;
            int dy = radius - h;
            if (dx * dx + dy * dy <= radius * radius) {
                SDL_RenderDrawPoint(renderer, centerX + dx, centerY + dy);
            }
        }
    }
}

//加载文字
void UI::drawTextHint(const char* text, int x, int y) {

    TTF_Font* font = TTF_OpenFont("simkai.ttf", 28);//字体字号
    if (!font) {
        std::cerr << "font failed" << TTF_GetError <<std::endl;
        return;
    }

    //将文字渲染在surface（surface位于内存中）
    SDL_Surface* surface = TTF_RenderUTF8_Solid(font, text, COLOR_BLACK);
    if (!surface) {
        std::cerr << "surface failed" << TTF_GetError << std::endl;
        return;
    }

    //surface转为texture（位于显存，渲染更快）
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (!texture) {
        std::cerr << "texture failed " << SDL_GetError() << std::endl;
        SDL_FreeSurface(surface);
        TTF_CloseFont(font);
        return;
    }

    //rect的位置和大小
    SDL_Rect rect = { x, y, surface->w, surface->h };
    SDL_RenderCopy(renderer, texture, nullptr, &rect);//纹理渲染

    // 释放资源
    SDL_DestroyTexture(texture);
    SDL_FreeSurface(surface);
    TTF_CloseFont(font);
}

void UI::update(const Game& game) {
    // 清屏
    SDL_SetRenderDrawColor(renderer, 240, 190, 100, 255); // 棋盘木色
    SDL_RenderClear(renderer);

    // 获取棋盘数据（const引用避免拷贝）
    const Board& board = game.getBoard();
    const auto& grid = board.getGrid();


    SDL_SetRenderDrawColor(renderer, COLOR_BLACK.r, COLOR_BLACK.g, COLOR_BLACK.b, COLOR_BLACK.a);
    for (int i = 0; i < BOARD_SIZE; i++) {
        // 横线
        SDL_RenderDrawLine(
            renderer,
            MARGIN,//x1
            MARGIN + i * CELL_SIZE,//y1
            MARGIN + (BOARD_SIZE - 1) * CELL_SIZE,//x2
            MARGIN + i * CELL_SIZE//y2
        );
        // 竖线
        SDL_RenderDrawLine(
            renderer,
            MARGIN + i * CELL_SIZE,
            MARGIN,
            MARGIN + i * CELL_SIZE,
            MARGIN + (BOARD_SIZE - 1) * CELL_SIZE
        );
    }

    // 绘制棋子
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            CellState state = grid[row][col];
            if (state != EMPTY) {
                int x = MARGIN + col * CELL_SIZE;
                int y = MARGIN + row * CELL_SIZE;
                SDL_Color color = (state == BLACK) ? COLOR_BLACK : COLOR_WHITE;

                // 绘制棋子
                drawFilledCircle(x, y, CELL_SIZE / 2 - 2, color);
                // 绘制边框
                if (state == WHITE) {
                    drawCircle(x, y, CELL_SIZE / 2 - 2, COLOR_BLACK);
                }
            }
        }
    }

    const char* hint = nullptr;
    switch (game.getStatus()) {

    case PLAYING:
        hint = (game.order == BLACK) ? "Black's turn" : "White's turn";
        break;
    case BLACK_WIN:
        hint = "Black wins!";
        break;
    case WHITE_WIN:
        hint = "White wins!";
        break;

    }
    drawTextHint(hint, MARGIN, WINDOW_HEIGHT - 30);

    // 刷新屏幕
    SDL_RenderPresent(renderer);


}

//获取鼠标位置
SDL_Event UI::getEvent(int& row, int& col) {
    SDL_Event event;
    // SDL_PollEvent 取出一个事件
    while (SDL_PollEvent(&event)) {
        //按下鼠标左键
        if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
            //减去边缘空白
            int x = event.button.x - MARGIN;
            int y = event.button.y - MARGIN;

            if (x >= 0 && x < BOARD_SIZE_PX && y >= 0 && y < BOARD_SIZE_PX) {
                col = (x+CELL_SIZE/2)/ CELL_SIZE;
                row = (y+CELL_SIZE/2) / CELL_SIZE;
            }
        }
    }
    return event;
}

//退出
bool UI::isQuit(const SDL_Event& event) {
    return event.type == SDL_QUIT ||
        (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE);
}

void UI::reset() {
    // 清空渲染器
    SDL_SetRenderDrawColor(renderer, 240, 190, 100, 255);
    SDL_RenderClear(renderer);
    SDL_RenderPresent(renderer);
}


GameMode UI::showModeSelection() 
{
    GameMode mode = PVP;
    bool selected = false;

    SDL_SetRenderDrawColor(renderer, 240, 190, 100, 255);
    SDL_RenderClear(renderer);
    drawTextHint("Press 1 to select PVP|Press 2 to select PVE", MARGIN, WINDOW_HEIGHT / 2);
    SDL_RenderPresent(renderer);


    while (!selected) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {

            if (event.type == SDL_QUIT) {
                selected = true;
                SDL_PushEvent(&event);
            }

            // 按1 = PVP，按2 = PVE
            if (event.type == SDL_KEYDOWN) {
                if (event.key.keysym.sym == SDLK_1) {
                    mode = PVP;
                    selected = true;
                }
                else if (event.key.keysym.sym == SDLK_2) {
                    mode = PVE;
                    selected = true;
                }
                else if (event.key.keysym.sym == SDLK_ESCAPE) {
                    selected = true;
                    SDL_Event quit_event;
                    quit_event.type = SDL_QUIT;
                    SDL_PushEvent(&quit_event); // 模拟一个退出信号给 main
                }
            }

            /*else if (event.type == SDL_QUIT) {
                selected = true;}*/
            
        }
        SDL_Delay(10);

    }
    return mode;
}