/* The general piece class file */

class Piece {
    char* name;
    char model;
    int base_mvt;
    int base_pwr;
    char* special_rule;

public:
    Piece();
    ~Piece();
    char get_model();
    char* get_special_rule();
    char* get_name();
    int get_base_mvt();
    int get_base_pwr();
    char* get_full_rule();
};

/* EOF */