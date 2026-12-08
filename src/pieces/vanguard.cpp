/* The vanguard class file */

#ifndef PIECES
#define PIECES
#include "pieces.cpp"
#endif

class Vanguard : public Piece {

public:
    Vanguard();
    ~Vanguard();
    virtual bool is_vanguard();
    virtual bool is_void();
};

Vanguard::Vanguard() {
    set_name("Vanguard");
    set_model('V');
    set_base_mvt(4);
    set_base_pwr(2);
    set_special_rule("Gains +1 attack strength when it uses all 4 of its Movement to reach a target. The 4 Movement must be the shortest path to the target. Rewards aggressive positioning.");
}

Vanguard::~Vanguard() {}

bool Vanguard::is_vanguard() { return true; }

bool Vanguard::is_void() { return false; }

/* EOF */