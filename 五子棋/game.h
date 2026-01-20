#ifndef GAME_H
#define GAME_H
#include "board.h"
#include"ai.h"
#include <vector>



const CellState PLAYER1 = BLACK;//玩家1执黑棋
const CellState PLAYER2 = WHITE;//玩家2（或者是人机）执白棋
enum GameMode { PVP, PVE };
enum GameStatus { PLAYING, BLACK_WIN, WHITE_WIN, DRAW };

class Game {
private:

    Board board;

    std::vector<std::pair<int, int>> history;/*记录落子历史，
                                             即最后落子的地方是哪里，用来判断胜负等等*/

public:
    CellState order = PLAYER1; //轮次变量，每过一轮进行切换

   
    GameStatus getStatus() const;
    void makeAIMove();
    bool simulationMove(int row, int col, CellState color);/*用于minimax算法中模拟落子*/
    void undoMove(int row, int col);/*回溯到上一步*/

    //重置游戏状态
    void reset();

    //玩家走一步
    bool makePLAYERmove(int row, int col);

    //返回board的状态
    const Board& getBoard() const {
        return board;
    }
    int lastrow = -1, lastcol = -1;
};

#endif
