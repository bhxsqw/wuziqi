#ifndef BOARD_H
#define BOARD_H




const int BOARD_SIZE = 15;//棋盘大小为15*15
enum CellState { EMPTY, BLACK, WHITE };//表示在某个格子的状态黑棋白棋or空，分别为0，1，2

class Board {
private:
    CellState grid[BOARD_SIZE][BOARD_SIZE] = { EMPTY };
    int size;//棋盘大小
   
public:

    // 获取格子状态
    CellState getCell(int x, int y) const;
    // 返回指定位置的棋子状态

    //  清空棋盘
    void clear();

    // 棋盘落子
    void setCell(int row, int col, CellState state);

    // 获取棋盘状态
    const auto& getGrid() const {  //避免高代价的拷贝
        return grid; 
    }

};

#endif