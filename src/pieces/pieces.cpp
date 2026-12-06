/* The general piece class file */

#include <string>

class Piece {
    std::string name;
    char model;
    int base_mvt;
    int base_pwr;
    std::string special_rule;

public:
    Piece();
    ~Piece();
    void set_model(char);
    char get_model();
    std::string get_special_rule();
    std::string get_name();
    int get_base_mvt();
    int get_base_pwr();
    std::string get_full_rule();
};

/* EOF */