#pragma once
#include <array>
#include <vector>

enum Cell : int { EMPTY=0, A_PAWN=1, B_PAWN=2, A_KING=3, B_KING=4 };
using Board = std::array<std::array<int,8>,8>;

struct Step { int r0,c0,r1,c1; };
struct Move {
    Step step;
    int  cap_r = -1;
    int  cap_c = -1;
};

void init_board(Board& b);

bool is_inside(int r,int c);
int  owner(int cell);
bool is_king(int cell);

bool has_mandatory_capture(const Board& b,int player);

int  gen_legal_moves(const Board& b,int player,std::vector<Move>& out);

bool apply_move(Board& b,const Move& m,int player,bool& crowned,bool& another_jump);

bool is_game_over(const Board& b,int player);