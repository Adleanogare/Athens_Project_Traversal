/* The general piece class file */

#ifndef PIECES
#define PIECES
// Contents of header
#endif

#include <string>

class Piece {
    std::string name;
    char model;
    int owner;
    int base_mvt;
    int base_pwr;
    std::string special_rule;

public:
    Piece(std::string = "Debug", char = 'B',int = -1 ,int = 0, int = 0, std::string special_rule = "Debug Piece");
    virtual ~Piece();
    void set_name(std::string);
    void set_model(char);
    void set_owner(int);
    void set_base_mvt(int);
    void set_base_pwr(int);
    void set_special_rule(std::string);
    std::string get_name();
    char get_model();
    int get_owner();
    int get_base_mvt();
    int get_base_pwr();
    std::string get_special_rule();
    std::string get_full_rule();
    virtual bool is_explorer();
    virtual bool is_sentinel();
    virtual bool is_vanguard();
    virtual bool is_void();
};

Piece::Piece(std::string name, char model, int owner, int base_mvt, int base_pwr, std::string special_rule) {
    this->name = name;
    this->model = model;
    this->owner = owner;
    this->base_mvt = base_mvt;
    this->base_pwr = base_pwr;
    this->special_rule = special_rule;
}

Piece::~Piece() {}

void Piece::set_name(std::string name) { this->name = name; }

void Piece::set_model(char model) { this->model = model; }

void Piece::set_owner(int owner) { this->owner = owner; }

void Piece::set_base_mvt(int base_mvt) { this->base_mvt = base_mvt; }

void Piece::set_base_pwr(int base_pwr) { this->base_pwr = base_pwr; }

void Piece::set_special_rule(std::string special_rule) { this->special_rule = special_rule; }

std::string Piece::get_name() { return this->name; }

char Piece::get_model() { return this->model; }

int Piece::get_owner() { return this->owner; }

int Piece::get_base_mvt() { return this->base_mvt; }

int Piece::get_base_pwr() { return this->base_pwr; }

std::string Piece::get_special_rule() { return this->special_rule; }

std::string Piece::get_full_rule() {
    return "Piece : " + get_name() + "\nModel : " + get_model() + "\nBase Power : " + std::to_string(get_base_pwr()) + "\nBase Movement : " + std::to_string(get_base_mvt()) + "\nSpecial Rule : " + get_special_rule() + "\n";
}

bool Piece::is_explorer() { return false; }

bool Piece::is_sentinel() { return false; }

bool Piece::is_vanguard() { return false; }

bool Piece::is_void() { return true; }

/* EOF */