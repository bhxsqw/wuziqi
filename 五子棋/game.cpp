#include <iostream>
#include "game.h"

//重置状态
void Game::reset() {
    board.clear();
    history.clear();
    order = PLAYER1;
    lastrow = -1;
    lastcol = -1;
}


GameStatus Game::getStatus() const
{
    //  如果还没有落子，直接返回进行中
    if (history.empty()) {
        return PLAYING;
    }

    //记录最后的落子位置和棋子的颜色
    int r = history.back().first;
    int c = history.back().second;
    CellState lastPlayer = board.getCell(r, c);

    if (lastPlayer == EMPTY) return PLAYING;

    const auto& grid = board.getGrid(); 
    

    // 定义四个方向向量：水平、垂直、主对角线、次对角线
    int directions[4][2] = { {1, 0},  {0, 1},  {1, 1},  {1, -1} };

    for (int k = 0; k < 4; ++k) {
        int dx = directions[k][0];
        int dy = directions[k][1];
        int count = 1;

        // 向正方向延伸计数 
        for (int p = 1; p <= 4; ++p) {
            int newRow = lastrow + dx * p;
            int newCol = lastcol + dy * p;

            if (newRow >= 0 && newRow < BOARD_SIZE &&
                newCol >= 0 && newCol < BOARD_SIZE &&
                grid[newRow][newCol] == lastPlayer) {
                count++;
            }
            else {
                break;
            }
        }

        // 向反方向延伸计数 
        for (int p = 1; p <= 4; ++p) {
            int newRow = lastrow - dx * p;
            int newCol = lastcol - dy * p;
            if (newRow >= 0 && newRow < BOARD_SIZE &&
                newCol >= 0 && newCol < BOARD_SIZE &&
                grid[newRow][newCol] == lastPlayer) {
                count++;
            }
            else {
                break;
            }
        }

        // 判断该方向总数是否达到5
        if (count >= 5) {
            if (lastPlayer == PLAYER1) {
                return BLACK_WIN;  // 黑棋获胜
            }
            else {
                return WHITE_WIN;  // 白棋获胜
            }
        }
    }


    //  四个方向都检查完，没有五连，则游戏继续
    return PLAYING;
}


AI ai;
const int depth = 3;
void Game::makeAIMove()
{
    std::cout << "AI正在计算，请稍等" << endl;

    Location best_loca = ai.findBestMove(*this, depth);

    int bestRow = best_loca.row;
    int bestCol = best_loca.col;

    //  在真实棋盘上落子
    if (board.getCell(bestRow, bestCol) == EMPTY) {
        board.setCell(bestRow, bestCol, PLAYER2); // AI是白棋
        std::cout << "AI" << "(白)"
            << "在(" << bestRow << "," << bestCol << ")落子" << endl;
        history.push_back({ bestRow, bestCol });//记录最后一次落子的位置

        // 更新上一步记录
        lastrow = bestRow;
        lastcol = bestCol;
        order = PLAYER1;

    }
}

bool Game::makePLAYERmove(int row, int col) {

    if (board.getCell(row, col) != EMPTY) {
        return false;
    }

    // 执行落子
    board.setCell(row, col, order);
    history.push_back({ row, col });

    //更新变量
    lastrow = row;
    lastcol = col;

    //  落子后更新胜负状态
   // GameStatus Status = getStatus();

    // 调试信息 
    std::cout << "玩家" << (order == PLAYER1 ? "1（黑）" : "2（白）")
        << "在(" << row << "," << col << ")落子" << std::endl;

    return true; // 落子成功
}

//模拟落子
bool Game::simulationMove(int row, int col, CellState color)
{
    if (board.getCell(row, col) != EMPTY)
    {
        return false;
    }
    board.setCell(row, col, color);
    history.push_back({ row, col });
    return true;
}


void Game::undoMove(int row, int col)
{
    if (board.getCell(row, col) != EMPTY)
    {
        board.setCell(row, col, EMPTY);
        if (!history.empty()) {
            history.pop_back();
        }
    }
}