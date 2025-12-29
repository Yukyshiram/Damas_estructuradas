#include "engine.hpp"
#include <algorithm>
using std::vector;

static inline int forward_dir(int player){ return (player==1 ? +1 : -1); }
bool is_inside(int r,int c){ return r>=0 && r<8 && c>=0 && c<8; }

int owner(int cell){
    if(cell==A_PAWN || cell==A_KING) return 1;
    if(cell==B_PAWN || cell==B_KING) return 2;
    return 0;
}
bool is_king(int cell){ return cell==A_KING || cell==B_KING; }

static inline bool enemy_of(int me,int cell){
    int o=owner(cell);
    return o!=0 && o!=me;
}

void init_board(Board& b){
    for(auto& row: b) row.fill(EMPTY);
    for(int r=0;r<3;r++)
        for(int c=0;c<8;c++)
            if(((r+c)&1)==1) b[r][c]=A_PAWN;
    for(int r=5;r<8;r++)
        for(int c=0;c<8;c++)
            if(((r+c)&1)==1) b[r][c]=B_PAWN;
}

// helpers 
static inline bool can_crown(int cell,int row,int player){
    if(is_king(cell)) return false;
    if(player==1 && row==7 && cell==A_PAWN) return true;
    if(player==2 && row==0 && cell==B_PAWN) return true;
    return false;
}

static void gen_simple_moves(const Board& b,int player,int r,int c,vector<Move>& out){
    int v=b[r][c]; if(owner(v)!=player) return;
    const int dirs[4][2]={{+1,+1},{+1,-1},{-1,+1},{-1,-1}};

    if(!is_king(v)){
        for(auto& d:dirs){
            int dr=d[0], dc=d[1];
            if(dr!=forward_dir(player)) continue;
            int r1=r+dr, c1=c+dc;
            if(is_inside(r1,c1) && b[r1][c1]==EMPTY)
                out.push_back({{r,c,r1,c1}, -1,-1});
        }
    }else{
        for(auto& d:dirs){
            int dr=d[0], dc=d[1];
            int r1=r+dr, c1=c+dc;
            while(is_inside(r1,c1) && b[r1][c1]==EMPTY){
                out.push_back({{r,c,r1,c1}, -1,-1});
                r1+=dr; c1+=dc;
            }
        }
    }
}

static void gen_captures_from(const Board& b,int player,int r,int c,vector<Move>& out){
    int v=b[r][c]; if(owner(v)!=player) return;
    const int dirs[4][2]={{+1,+1},{+1,-1},{-1,+1},{-1,-1}};

    if(!is_king(v)){
        for(auto& d:dirs){
            int dr=d[0], dc=d[1];
            int r1=r+dr, c1=c+dc;
            int r2=r+2*dr, c2=c+2*dc;
            if(!is_inside(r2,c2)) continue;
            if(enemy_of(player,b[r1][c1]) && b[r2][c2]==EMPTY)
                out.push_back({{r,c,r2,c2}, r1,c1});
        }
    }else{
        for(auto& d:dirs){
            int dr=d[0], dc=d[1];
            int rr=r+dr, cc=c+dc;
            while(is_inside(rr,cc) && b[rr][cc]==EMPTY){ rr+=dr; cc+=dc; }
            if(is_inside(rr,cc) && enemy_of(player,b[rr][cc])){
                int er=rr, ec=cc; rr+=dr; cc+=dc;
                while(is_inside(rr,cc) && b[rr][cc]==EMPTY){
                    out.push_back({{r,c,rr,cc}, er,ec});
                    rr+=dr; cc+=dc;
                }
            }
        }
    }
}

static int capture_chain_len(Board b,int player,const Move& m){
    int v=b[m.step.r0][m.step.c0];
    b[m.step.r0][m.step.c0]=EMPTY;
    b[m.step.r1][m.step.c1]=v;
    if(m.cap_r!=-1) b[m.cap_r][m.cap_c]=EMPTY;

    if(can_crown(v, m.step.r1, player)){
        b[m.step.r1][m.step.c1]=(player==1?A_KING:B_KING);
        return 1;
    }
    vector<Move> next;
    gen_captures_from(b,player,m.step.r1,m.step.c1,next);
    if(next.empty()) return 1;
    int best=0;
    for(const auto& nm: next) best = std::max(best, capture_chain_len(b,player,nm));
    return 1+best;
}

bool has_mandatory_capture(const Board& b,int player){
    for(int r=0;r<8;r++)
        for(int c=0;c<8;c++)
            if(owner(b[r][c])==player){
                vector<Move> caps; gen_captures_from(b,player,r,c,caps);
                if(!caps.empty()) return true;
            }
    return false;
}

int gen_legal_moves(const Board& b,int player,vector<Move>& out){
    out.clear();
    vector<Move> caps;
    for(int r=0;r<8;r++)
        for(int c=0;c<8;c++)
            if(owner(b[r][c])==player)
                gen_captures_from(b,player,r,c,caps);

    if(!caps.empty()){
        int best=0;
        vector<std::pair<Move,int>> tmp; tmp.reserve(caps.size());
        for(const auto& m:caps){ int len=capture_chain_len(b,player,m); tmp.push_back({m,len}); best=std::max(best,len); }
        for(const auto& pr: tmp) if(pr.second==best) out.push_back(pr.first);
        return (int)out.size();
    }

    for(int r=0;r<8;r++)
        for(int c=0;c<8;c++)
            if(owner(b[r][c])==player)
                gen_simple_moves(b,player,r,c,out);
    return (int)out.size();
}

static bool same_move(const Move& a,const Move& b){
    return a.step.r0==b.step.r0 && a.step.c0==b.step.c0 &&
           a.step.r1==b.step.r1 && a.step.c1==b.step.c1 &&
           a.cap_r==b.cap_r && a.cap_c==b.cap_c;
}

bool apply_move(Board& b,const Move& m,int player,bool& crowned,bool& another_jump){
    crowned=false; another_jump=false;

    vector<Move> legal; gen_legal_moves(b,player,legal);
    auto it=std::find_if(legal.begin(),legal.end(),[&](const Move& x){ return same_move(x,m); });
    if(it==legal.end()) return false;

    int v=b[m.step.r0][m.step.c0];
    b[m.step.r0][m.step.c0]=EMPTY;
    b[m.step.r1][m.step.c1]=v;

    bool was_cap = (m.cap_r!=-1);
    if(was_cap) b[m.cap_r][m.cap_c]=EMPTY;

    if(can_crown(v, m.step.r1, player)){
        b[m.step.r1][m.step.c1]=(player==1?A_KING:B_KING);
        crowned=true;
        return true;
    }

    if(was_cap){
        vector<Move> caps; gen_captures_from(b,player,m.step.r1,m.step.c1,caps);
        another_jump = !caps.empty();
    }
    return true;
}

bool is_game_over(const Board& b,int player){
    bool hasPiece=false;
    for(int r=0;r<8;r++){
        for(int c=0;c<8;c++){
            if(owner(b[r][c])==player){ hasPiece=true; break; }
        }
        if(hasPiece) break;
    }
    if(!hasPiece) return true;

    vector<Move> mv;
    return gen_legal_moves(b,player,mv)==0;
}