/* The explorer class file */

#include "pieces.cpp"

#include <string>

class Explorer : public Piece {
    std::string name;
    char model;
    int base_mvt;
    int base_pwr;
    std::string special_rule;

public:
    Explorer();
    ~Explorer();
};

Explorer::Explorer() {
    this->name = "Explorer";
    this->model = 'E';
    this->base_mvt = 5;
    this->base_pwr = 1;
    this->special_rule = "Instead of its normal movement, can move 1 square diagonally or leap 2 squares in a single direction (forward, backward, left, or right) from its starting position, ignoring height cost. The most mobile piece on the board.";
}


/* EOF */