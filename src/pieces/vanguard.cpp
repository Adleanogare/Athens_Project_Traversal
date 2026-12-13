/* The vanguard class file */

#ifndef PIECES
#define PIECES
#include "pieces.cpp"
#endif

class Vanguard : public Piece {

public:
    Vanguard(int = -1);
    ~Vanguard();
    virtual bool is_vanguard();
    virtual bool is_void();
};

Vanguard::Vanguard(int owner) {
    set_name("Vanguard");
    set_owner(owner);
    if (owner == 0) {
        set_model('V');
    } else {
        set_model('v');
    }
    set_base_mvt(4);
    set_base_pwr(2);
    set_special_rule("Gains +1 attack strength when it uses all 4 of its Movement to reach a target. The 4 Movement must be the shortest path to the target. Rewards aggressive positioning.");
}

Vanguard::~Vanguard() {}

bool Vanguard::is_vanguard() { return true; }

bool Vanguard::is_void() { return false; }

/* EOF */