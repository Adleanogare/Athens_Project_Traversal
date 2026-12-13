/* The explorer class file */

#ifndef PIECES
#define PIECES
#include "pieces.cpp"
#endif

class Explorer : public Piece {

public:
    Explorer(int = -1);
    ~Explorer();
    virtual bool is_explorer();
    virtual bool is_void();
};

Explorer::Explorer(int owner) {
    set_name("Explorer");
    set_owner(owner);
    if (owner == 0) {
        set_model('E');
    } else {
        set_model('e');
    }
    set_base_mvt(5);
    set_base_pwr(1);
    set_special_rule("Instead of its normal movement, can move 1 square diagonally or leap 2 squares in a single direction (forward, backward, left, or right) from its starting position, ignoring height cost. The most mobile piece on the board.");
}

Explorer::~Explorer() {}

bool Explorer::is_explorer() { return true; }

bool Explorer::is_void() { return false; }

/* EOF */