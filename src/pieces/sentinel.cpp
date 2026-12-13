/* The sentinel class file */

#ifndef PIECES
#define PIECES
#include "pieces.cpp"
#endif

class Sentinel : public Piece {

public:
    Sentinel(int = -1);
    ~Sentinel();
    virtual bool is_sentinel();
    virtual bool is_void();
};

Sentinel::Sentinel(int owner) {
    set_name("Sentinel");
    set_owner(owner);
    if (owner == 0) {
        set_model('S');
    } else {
        set_model('s');
    }
    set_base_mvt(3);
    set_base_pwr(3);
    set_special_rule("If a Sentinel is the first piece of either side to finish off the board, that player wins immediately. The most valuable and dangerous piece.");
}

Sentinel::~Sentinel() {}

bool Sentinel::is_sentinel() { return true; }

bool Sentinel::is_void() { return false; }

/* EOF */