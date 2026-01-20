#include "board.h"


void Board::setCell(int row, int col, CellState state) {

    if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE) {
        return;
    }

    grid[row][col] = state;
}


CellState Board::getCell(int row, int col) const {

    if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE) {
        return EMPTY;
    }

    return grid[row][col];
}


void Board::clear()
{
    for (int r = 0; r < BOARD_SIZE; r++)
    {
        for (int c = 0; c < BOARD_SIZE; c++)
        {
            setCell(r, c, EMPTY);
        }
    }
}