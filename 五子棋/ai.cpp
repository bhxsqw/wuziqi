#include "board.h"
#include "game.h"
#include "ai.h"
#include <iostream>
#include <climits>

//初始化棋形的分数
void AI::setPatternScore()
{
	patternScoreMap["22222"] = 200000;
	patternScoreMap["022220"] = 50000;
	patternScoreMap["022221"] = 3000;
	patternScoreMap["122220"] = 3000;
	patternScoreMap["02220"] = 1000;
	patternScoreMap["020220"] = 1000;
	patternScoreMap["022020"] = 1000;
	patternScoreMap["0220"] = 300;
	patternScoreMap["02020"] = 300;

}

//初始化各位置的分数
void AI::setPositionValue()
{
	const int center = BOARD_SIZE / 2;
	for (int r = 0; r < BOARD_SIZE; r++)
	{
		for (int c = 0; c < BOARD_SIZE; c++)
		{
			int position = max(fabs(r - center), fabs(c - center));
			position_value[r][c] = position * 10;
		}
	}
}

void AI::setZobristTable()
{
	mt19937_64 generator(0);
	for (int r = 0; r < BOARD_SIZE; r++)
	{
		for (int c = 0; c < BOARD_SIZE; c++)
		{
			for (int s = 0; s < 3; s++)
			{
				if (s == 0)
				{
					zobrist_table[r][c][s] = 0;
				}
				else
				{
					zobrist_table[r][c][s] = generator();
				}
			}
		}
	}
}

AI::AI()
{
	setPatternScore();
	setPositionValue();
	setZobristTable();
	right_count = 0;
}


uint64_t AI::getBoardHash(const Board& board)
{
	uint64_t hash = 0;
	for (int r = 0; r < BOARD_SIZE; r++)
	{
		for (int c = 0; c < BOARD_SIZE; c++)
		{
			CellState state = board.getCell(r, c);
			hash = hash ^ zobrist_table[r][c][state];
		}
	}
	return hash;
}


void AI::updateHash(int row, int col, CellState color)
{
	current_hash = current_hash ^ zobrist_table[row][col][color];
}


void AI::clearCache()
{
	if (hashScoreMap.size() > 100000)
	{
		int delete_stamp = current_stamp - 1000;
		for (auto it = hashScoreMap.begin(); it != hashScoreMap.end(); it++)
		{
			if (it->second.current_stamp < delete_stamp)
			{
				it = hashScoreMap.erase(it);
			}
		}

	}
}

//查找棋形对应分数
int AI::findPatternScore(const string& pattern) const
{
	vector<int>lengths = { 6,5,4 };
	for (int i = 0; i < lengths.size(); i++)
	{
		string sub_pattern = pattern.substr(0, lengths[i]);
		auto it = patternScoreMap.find(sub_pattern);
		if (it != patternScoreMap.end())
		{
			return it->second;
		}

	}
	return 0;
}


//查找棋形，并存入pattern
string getpattern(const Board& board, int startrow, int startcol, int length, int dr, int dc)
{
	string pattern;
	for (int i = 0; i < length; i++)
	{
		int r = startrow + i * dr;
		int c = startcol + i * dc;
		if (r < 0 || r >= BOARD_SIZE || c < 0 || c >= BOARD_SIZE)
		{
			pattern.push_back('1');/*棋盘外相当于对方棋子*/
		}
		else
		{
			CellState cell = board.getCell(r, c);

			if (cell == EMPTY)
			{
				pattern.push_back('0');
			}
			else if (cell == BLACK)
			{
				pattern.push_back('1');
			}
			else
			{
				pattern.push_back('2');
			}

		}
	}
	return pattern;
}

//转换评估视角
string convertPlayer(const string& pattern)
{
	string converted_pattern = pattern;
	for (int i = 0; i < pattern.size(); i++)
	{
		if (pattern[i] == '1')
		{
			converted_pattern[i] = '2';
		}
		else if (pattern[i] == '2')
		{
			converted_pattern[i] = '1';
		}
	}return converted_pattern;
}


//评估当前局面
int AI::evaluateBoard(const Game& game)
{

	const Board& board = game.getBoard();
	auto it = hashScoreMap.find(current_hash);
	if (it != hashScoreMap.end())
	{
		it->second.current_stamp = current_stamp;
		right_count++;
		return it->second.current_score;
	}
	int total_score = 0;
	int directions[4][2] = { {1, 0},  {0, 1},  {1, 1},  {1, -1} };

	for (int r = 0; r < BOARD_SIZE; r++)
	{
		for (int c = 0; c < BOARD_SIZE; c++)
		{
			for (int k = 0; k < 4; k++)
			{
				int dr = directions[k][0];
				int dc = directions[k][1];
				int r_pre = r - dr; int c_pre = c - dc;
				if (r_pre >= 0 && r_pre < BOARD_SIZE && c_pre >= 0 && c_pre < BOARD_SIZE)
				{
					CellState prev_cell = board.getCell(r_pre, c_pre);
					CellState curr_cell = board.getCell(r, c);
					if (prev_cell == curr_cell && prev_cell != EMPTY)
					{
						continue;
					}
				}
				string pat = getpattern(board, r, c, 6, dr, dc);
				string converted_pat = convertPlayer(pat);
				total_score = total_score + findPatternScore(pat) - findPatternScore(converted_pat);

			}
		}
	}
	Hash new_hash;
	new_hash.current_score = total_score;
	new_hash.current_stamp = current_stamp;
	hashScoreMap[current_hash] = new_hash;
	return total_score;
}


//核心算法
int AI::minimax(Game& game, int depth, bool isMaxNode, int alpha, int beta)
//α：max层的下界，继承给下一层的min
//β：min层的上界，继承给下一层的max
{
	if (depth == 0 || game.getStatus() != PLAYING)
		return evaluateBoard(game);
	if (isMaxNode)
	{
		int max_score = alpha;
		vector<struct Location>possible_loca = getPossibleMoves(game.getBoard());
		for (int i = 0; i < possible_loca.size(); i++)
		{
			int row = possible_loca[i].row;
			int col = possible_loca[i].col;
			/*Game simulated_game = game;*/
			game.simulationMove(row, col, WHITE);
			int new_score = minimax(game, depth - 1, false, alpha, beta);
			if (new_score > max_score)
			{
				max_score = new_score;
				alpha = new_score;
			}
			game.undoMove(row, col);
			if (alpha > beta)
			{
				break;
			}

		}
		return max_score;

	}
	else
	{
		int min_score = beta;
		vector<struct Location>possible_locas = getPossibleMoves(game.getBoard());
		for (int i = 0; i < possible_locas.size(); i++)
		{
			int row = possible_locas[i].row;
			int col = possible_locas[i].col;
			/*Game simulated_game = game;*/
			game.simulationMove(row, col, BLACK);
			int new_score = minimax(game, depth - 1, true, alpha, beta);
			if (new_score < min_score)
			{
				min_score = new_score;
				beta = new_score;
			}
			game.undoMove(row, col);
			if (alpha > beta)
			{
				break;
			}
		}
		return min_score;
	}
}


//获取待评估的位置
vector<struct Location>AI::getPossibleMoves(const Board& board)
{
	const int range = 2;
	vector<struct Location> possible_locas;
	bool is_empty = true;
	for (int r = 0; r < BOARD_SIZE; r++)
	{
		for (int c = 0; c < BOARD_SIZE; c++)
		{
			if (board.getCell(r, c) != EMPTY)
			{
				is_empty = false;
				break;
			}
		}
		if (is_empty == false) { break; }
	}
	if (is_empty == true)
	{
		Location loca = { BOARD_SIZE / 2,BOARD_SIZE / 2 };
		possible_locas.push_back(loca);
	}
	else {
		bool isvisited[BOARD_SIZE][BOARD_SIZE] = { false };
		for (int r = 0; r < BOARD_SIZE; r++)
		{
			for (int c = 0; c < BOARD_SIZE; c++)
			{
				if (board.getCell(r, c) != EMPTY)
				{
					for (int dr = -range; dr <= range; dr++)
						for (int dc = -range; dc <= range; dc++)
						{
							if (dr != 0 || dc != 0)
							{
								int x = r + dr;
								int y = c + dc;
								if (x < 0 || x >= BOARD_SIZE || y < 0 || y >= BOARD_SIZE)
								{
									continue;
								}
								if (isvisited[x][y] == false && board.getCell(x, y) == EMPTY)
								{
									Location loca = { x,y };
									possible_locas.push_back(loca);
									isvisited[x][y] = true;
								}
							}
						}
				}
			}
		}
	}
	/*for (int r = 0; r < BOARD_SIZE; r++)
	{
		for (int c = 0; c < BOARD_SIZE; c++)
		{
			if (board.getCell(r, c) == EMPTY)
			{
				Location loca = { r,c };
				possible_locas.push_back(loca);
			}
		}
	}*/
	sortByPosition(possible_locas);
	return possible_locas;
}


//启发式排序
void AI::sortByPosition(vector<Location>& possible_locas)
{
	for (int i = 0; i < possible_locas.size() - 1; i++)
	{
		int i_max = i;
		for (int j = i; j < possible_locas.size(); j++)
		{
			int j_row = possible_locas[j].row;
			int j_col = possible_locas[j].col;
			int i_max_row = possible_locas[i_max].row;
			int i_max_col = possible_locas[i_max].col;
			if (position_value[j_row][j_col] > position_value[i_max_row][i_max_col])
			{
				i_max = j;
			}
		}
		swap(possible_locas[i_max], possible_locas[i]);
	}
}


//获取最佳位置
struct Location AI::findBestMove(Game& game, int max_depth)
{
	Board board = game.getBoard();
	current_stamp++;
	if (current_stamp % 50 == 0)
	{
		clearCache();
	}
	current_hash = getBoardHash(board);
	int max_score = INT_MIN;
	Location best_loca = { -1,-1 };
	vector<Location> possi_locas = getPossibleMoves(board);
	cout << "可能的位置有" << possi_locas.size() << "个";
	for (int i = 0; i < possi_locas.size(); i++)
	{
		Location new_loca = possi_locas[i];
		game.simulationMove(new_loca.row, new_loca.col, WHITE);
		updateHash(new_loca.row, new_loca.col, WHITE);
		if (game.getStatus() == WHITE_WIN)
		{
			best_loca = new_loca;
			game.undoMove(new_loca.row, new_loca.col);
			updateHash(new_loca.row, new_loca.col, WHITE);
			break;
		}
		int new_score = minimax(game, max_depth - 1, false, INT_MIN, INT_MAX);
		if (new_score > max_score)
		{
			max_score = new_score;
			best_loca = new_loca;
		}
		game.undoMove(new_loca.row, new_loca.col);
		updateHash(new_loca.row, new_loca.col, WHITE);
	}
	cout << "落子在" << best_loca.row << "," << best_loca.col << ",分数为" << max_score << endl;
	cout << "缓存命中" << right_count << "个" << endl;
	return best_loca;
}

