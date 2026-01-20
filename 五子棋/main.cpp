#include "ui.h"

#include <iostream>

using namespace std;

void handleAIRound(Game& game);
void handlePLAYERRound(Game& game, int rol, int col);
void handleGameEnd(Game& game, UI& ui, GameMode& mode, bool& running, SDL_Event& event);

int main(int argc, char** argv) {

    // 初始化
    UI ui;
    Game game;

    // 模式选择
    GameMode mode = ui.showModeSelection();
    game.order = PLAYER1;
    bool running = true;

    //主循环
    while (running) {
        int row = -1, col = -1;
        SDL_Event event = ui.getEvent(row, col);

        //退出游戏判断
        if (ui.isQuit(event)) {
            running = false;
            break;
        }

        //画面更新
        ui.update(game);

        //处理落子
        if (game.getStatus() == PLAYING) {

            if (mode == PVE) {

                if (game.order == PLAYER1) {
                    handlePLAYERRound(game, row, col); // 传入点击的行列
                }

                else if (game.order == PLAYER2) {
                    //SDL_Delay(150);
                    handleAIRound(game);
                   
                }
            }
            // PVP模式：玩家1 + 玩家2
            else {
                handlePLAYERRound(game, row, col); // 双人都走玩家落子逻辑
            }
        }

        // 游戏结束处理
        handleGameEnd(game, ui, mode, running, event);
    }



    return 0;
}
void handlePLAYERRound(Game& game, int row, int col) {

    if (game.getStatus() != PLAYING || row < 0 || col < 0) {
        return;
    } // 调用落子函数
    bool moveSuccess = game.makePLAYERmove(row, col);
    if (moveSuccess) {
        // 落子成功后切换回合
       /* cout << (game.order == PLAYER2 ? "玩家1（黑）已落子" : "玩家2（白）已落子") << endl;*/
        game.order = (game.order == PLAYER1) ? PLAYER2 : PLAYER1;
    }
}

void handleAIRound(Game& game)
{
    if (game.getStatus() == PLAYING &&
        game.order == WHITE)
    {

        game.makeAIMove();
        /*   cout << "AI已经落子" << endl;*/
    }
}


void handleGameEnd(Game& game, UI& ui, GameMode& mode, bool& running, SDL_Event& event) {

    GameStatus status = game.getStatus();

    if (status != PLAYING) {

        ui.update(game);

        if (status == BLACK_WIN) cout << "黑棋获胜!" << endl;
        else if (status == WHITE_WIN) cout << "白棋获胜!" << endl;
        else cout << "平局!" << endl;

       
        /* Uint32 startTime = SDL_GetTicks();while (SDL_GetTicks() - startTime < 3000) { //等待3秒
            while (SDL_PollEvent(&event)) { //检查是否有退出事件
                if (ui.isQuit(event)) {
                    running = false;
                    return; // 发现退出信号，立即结束函数
                }
            }
            SDL_Delay(10); */
        SDL_Delay(2000);

        game.reset();
        mode = ui.showModeSelection();

        SDL_PollEvent(&event);
        if (ui.isQuit(event)) {
            running = false;
        }
    }
}


