/* The explorer class file */

#include "pieces.cpp"

class Explorer : public Piece {

public:
    Explorer();
    ~Explorer();
    virtual bool is_explorer();
};

Explorer::Explorer() {
    set_name("Explorer");
    set_model('E');
    set_base_mvt(5);
    set_base_pwr(1);
    set_special_rule("Instead of its normal movement, can move 1 square diagonally or leap 2 squares in a single direction (forward, backward, left, or right) from its starting position, ignoring height cost. The most mobile piece on the board.");
}

Explorer::~Explorer() {}

bool Explorer::is_explorer() { return true; }

/* EOF */