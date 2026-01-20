#ifndef AI_H
#define AI_H

#include "board.h"
//#include "game.h"
#include <string>
#include <unordered_map>
#include <vector>
#include <random>
using namespace std;

class Game;
struct Location { int row; int col; };

struct Hash {
	int current_score;
	int current_stamp;
};


class AI {
private:
	uint64_t zobrist_table[BOARD_SIZE][BOARD_SIZE][3];

	uint64_t current_hash;

	int current_stamp;

	int right_count;

	unordered_map<uint64_t, Hash> hashScoreMap;

	void setZobristTable();

	uint64_t getBoardHash(const Board& board);

	void updateHash(int row, int col, CellState color);

	void clearCache();

	unordered_map<string, int> patternScoreMap;

	void setPatternScore();

	int position_value[BOARD_SIZE][BOARD_SIZE];

	void setPositionValue();

public:
	AI();

	int findPatternScore(const string& pattern) const;

	int evaluateBoard(const Game& game);

	vector<struct Location>getPossibleMoves(const Board& board);

	void sortByPosition(vector<Location>& possible_locas);

	int minimax(Game& game, int depth, bool isMaxMode, int alpha, int beta);

	struct Location findBestMove(Game& game, int max_depth);

};


#endif
