/* The map class file */

#define N 10 /* The basic board size */

#include "tools.cpp"
#include "pieces/pieces.cpp"
#include "pieces/sentinel.cpp"
#include "pieces/explorer.cpp"
#include "pieces/vanguard.cpp"

#include <cstdlib> // TODO : Might need to change later with an home made random function
#include <ctime> /* Time to work */
#include <stdexcept>
#include <iostream>

class Map {
    int board_size;
    int** board_height; /* We will take 0 as the minimum height */
    Piece** pieces; /* Might be changed later to a piece type (first change done) */

public:
    Map(int = N);
    ~Map();
    bool is_valid();
    void fully_random_generation(int = 10);
    void fully_random_valid_generation(int = 10, int = 2048);
    void spread_generation(int = 10);
    //void spread_valid_generation(int = 10, int = 2048);
    Map rotate(bool = true); /* Clockwise if true  else the other way around */
    Map vertical_sym(bool = true); /* Left over right if false */
    Map horizontal_sym(bool = true); /* Top over bottom if true */
    Map desc_sym(bool = true); /* Top Right over Bottom Left */
    Map asc_sym(bool = true); /* Top Left over Bottom Right */
    Map cross_sym(); /* Left over everything */
    Map plus_sym(); /* Top Left over everything */
    char* to_string();
    void show();
    void invalid_change();
    int** valid_movement(int,int,int,int,int); /* Starting position of the piece */
    void exchange_piece(int, int, int, int);
    int** get_pieces_pos_of_player(int);
    Piece get_piece(int, int);
    int compute_strength(int, int, int, bool, int, int);
    bool valid_attack(int,int,int,int,int);
};

Map::Map(int size) {
    board_size = size;
    board_height = new int*[size]();
    pieces = new Piece*[size]();
    for (int i = 0; i < size; i++) {
        board_height[i] = new int[size]();
        pieces[i] = new Piece[size]();
        for (int j = 0; j < size; j++) {
            board_height[i][j] = -1; //not valid
            pieces[i][j] = Piece("Void", ' ',-1 , -1, -1, "Not a piece");
        }
    }
};

Map::~Map() {
    for (int i = 0; i < board_size; i++) {
        delete[] board_height[i];
        delete[] pieces[i]; 
    }
    delete[] board_height;
    delete[] pieces;
}

bool Map::is_valid() {

    int size = this->board_size;

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (this->board_height[i][j] < 0) {
                return false;
            } else if (i > 0 && absolute(this->board_height[i][j] - this->board_height[i-1][j]) > 2) { /* Using lazy check for and */
                return false;
            } else if (i < size-1 && absolute(this->board_height[i][j] - this->board_height[i+1][j]) > 2) { /* Using lazy check for and */
                return false;
            } else if (j > 0 && absolute(this->board_height[i][j] - this->board_height[i][j-1]) > 2) { /* Using lazy check for and */
                return false;
            } else if (j < size-1 && absolute(this->board_height[i][j] - this->board_height[i][j+1]) > 2) { /* Using lazy check for and */
                return false;
            } 
        }
    }

    return true;
}

void Map::invalid_change() {
    int size = this->board_size;

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (this->board_height[i][j] < 0) {
                pieces[i][j].set_model('X');
            } else if (i > 0 && absolute(this->board_height[i][j] - this->board_height[i-1][j]) > 2) { /* Using lazy check for and */
                pieces[i][j].set_model('W');
            } else if (i < size-1 && absolute(this->board_height[i][j] - this->board_height[i+1][j]) > 2) { /* Using lazy check for and */
                pieces[i][j].set_model('S');
            } else if (j > 0 && absolute(this->board_height[i][j] - this->board_height[i][j-1]) > 2) { /* Using lazy check for and */
                pieces[i][j].set_model('A');
            } else if (j < size-1 && absolute(this->board_height[i][j] - this->board_height[i][j+1]) > 2) { /* Using lazy check for and */
                pieces[i][j].set_model('D');
            } else {
                pieces[i][j].set_model(' ');
            }
        }
    }
}

void Map::fully_random_generation(int max_height) {
    std::srand(std::time(nullptr)); // Graine avec le temps actuel
    for (int i = 0; i < this->board_size; i++) {
        for (int j = 0; j < this->board_size; j++) {
            this->board_height[i][j] = std::rand() % max_height;
        }
    }
}

void Map::fully_random_valid_generation(int max_height, int max_attempt) {
    
    int try_nb = 1;
    this->fully_random_generation(max_height);
    
    while (try_nb < max_attempt && !this->is_valid()) {
        this->fully_random_generation(max_height);
        try_nb += 1;
    }
    if (try_nb == max_attempt) {throw std::runtime_error("Failed to generate a valid map in time.");}
}

void Map::spread_generation(int max_height) {
    std::srand(std::time(nullptr)); // Graine avec le temps actuel

    this->board_height[0][0] = std::rand() % max_height;
    for (int i = 1; i < this->board_size; i++) {
        int a = std::min(max_height, this->board_height[0][i-1] + 2);
        int b = std::max(0, this->board_height[0][i-1] - 2);
        this->board_height[0][i] = std::rand() % (a-b+1) + b;

        int c = std::min(max_height, this->board_height[i-1][0] + 2);
        int d = std::max(0, this->board_height[i-1][0] - 2);
        this->board_height[i][0] = std::rand() % (c-d+1) + d;
    }

    for (int i = 1; i < this->board_size; i++) { // the fill order could be different
        for (int j = 1; j < this->board_size; j++) { // We seek to update [i][j] here
            int a = std::min(max_height, this->board_height[i-1][j] + 2);
            int b = std::max(0, this->board_height[i-1][j] - 2);
            int c = std::min(max_height, this->board_height[i][j-1] + 2);
            int d = std::max(0, this->board_height[i][j-1] - 2);
            int mini = std::max(b,d);
            int maxi = std::min(a,c);
            if (mini > maxi) {
                throw std::range_error("Failed to generate a valid map");
            } else {
                this->board_height[i][j] = rand()%(maxi-mini+1) + mini;
            }
        }
    }
}

/* Useless when doing the math
void Map::spread_valid_generation(int max_height, int max_attempt) {
    
    int try_nb = 0;
    try {
        this->spread_generation(max_height);
    } catch (const std::range_error& e) {}
    
    
    while (try_nb < max_attempt && !this->is_valid()) {
        try {
            try_nb += 1;
            this->spread_generation(max_height);
        } catch (const std::range_error& e) {}
    }
    if (try_nb == max_attempt) {throw std::range_error("Failed to generate a valid map in time.");}
}
*/

Map Map::rotate(bool clockwise) {

    int size = this->board_size;

    Map rotated = Map(size);

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (clockwise) {
                // i=0,j=0 goes to i=0,j=n | i=0,j=n goes to i=n,j=n | i=n,j=n goes to i=n,j=0
                // i=0,j=k goes to i=k,j=n | i=k,j=0 goes to i=0,j=k | i,j = j,n-i 
                rotated.board_height[j][size-1-i] = this->board_height[i][j];
            } else {
                rotated.board_height[size-1-j][i] = this->board_height[i][j];
            }
        }
    }

    return rotated;
}

Map Map::horizontal_sym(bool top_over_bottom) {

    int size = this->board_size;

    Map hori_sym = Map(size);

    for (int i = 0; i < (size+1)/2; i++) {
        for (int j = 0; j < size; j++) {
            if (top_over_bottom) { 
                hori_sym.board_height[i][j] = this->board_height[i][j];
                hori_sym.board_height[size-1-i][j] =  this->board_height[i][j];
            } else {
                hori_sym.board_height[i][j] = this->board_height[size-1-i][j];
                hori_sym.board_height[size-1-i][j] =  this->board_height[size-1-i][j];
            }
        }
    }

    return hori_sym;
}

Map Map::vertical_sym(bool left_over_right) {
    return this->rotate(left_over_right).horizontal_sym().rotate(!left_over_right);
}

Map Map::plus_sym() {
    return this->horizontal_sym().vertical_sym();
}

Map Map::asc_sym(bool top_left_over) {
    
    int size = this->board_size;

    Map sym = Map(size);

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size-i; j++) {
            if (top_left_over) { 
                sym.board_height[i][j] = this->board_height[i][j];
                sym.board_height[size-1-j][size-1-i] =  this->board_height[i][j];
            } else {
                sym.board_height[i][j] = this->board_height[size-1-j][size-1-i];
                sym.board_height[size-1-j][size-1-i] =  this->board_height[size-1-j][size-1-i];
            }
        }
    }

    return sym;
}

Map Map::desc_sym(bool top_right_over) {
    return this->rotate(!top_right_over).asc_sym().rotate(top_right_over);
}

Map Map::cross_sym() {
    return this->asc_sym().desc_sym(false);
}

char* Map::to_string() {
    /* In the form of :
    |---|'\n' : 1 '|' + '---|'*size + 1 '\n' for a line 
    |# 1|'\n' : * 1 + line*2
    |---|'\0' + 1 '\0'

    Assuming a bounded height of 9, else height will overflow with other ascii characters.
    */

    int size = this->board_size;
    int size_M = (1+2*size);
    int size_N = 2 * size_M; 

    char* map_str = new char[size_N*size_M]();

    for (int i = 0; i < size; i++) {
        map_str[size_N*(2*i+1)] = '|';
        map_str[size_N*(2*(i+1))] = '|';
        map_str[size_N*(2*i+1)-1] = '\n';
        map_str[size_N*(2*(i+1))-1] = '\n';
        map_str[1+4*i + size_N*(size_M - 1)] = '-';
        map_str[2+4*i + size_N*(size_M - 1)] = '-';
        map_str[3+4*i + size_N*(size_M - 1)] = '-';
        map_str[4+4*i + size_N*(size_M - 1)] = '|';
        for (int j = 0; j < size; j++) {
            map_str[1+4*j + size_N*2*i] = '-';
            map_str[2+4*j + size_N*2*i] = '-';
            map_str[3+4*j + size_N*2*i] = '-';
            map_str[4+4*j + size_N*2*i] = '|';
            map_str[1+4*j + size_N*(2*i+1)] = pieces[i][j].get_model();
            map_str[2+4*j + size_N*(2*i+1)] = ' ';
            map_str[3+4*j + size_N*(2*i+1)] = this->board_height[i][j] + 48; // In ascii '0' = 0 + 48
            map_str[4+4*j + size_N*(2*i+1)] = '|';
        }
    }

    map_str[0] = '|';
    map_str[size_N*size_M-1] = '\0';

    return map_str;
}

void Map::show() {
    std::cout << this->to_string() << std::endl;
}

int** Map::valid_movement(int start_x, int start_y, int x, int y, int move_left) {
    /* for a piece in position (x,y) 
    *  return a map like object with :
    *  MAX_INT >= board_size if it can't atteign a position
    *  min movement need to go to a a,b postion
    */
    int size = this->board_size;
    int** valid_mov = new int*[size]();
    for (int i = 0; i < size; i++) {
        valid_mov[i] = new int[size]();
        for (int j = 0; j < size; j++) {
            valid_mov[i][j] = size; //not valid
        }
    }

    if (move_left > 0) {

        int** valid_mov_explorer = valid_movement(-1, -1, -1, -1, -1); /* Used to get a matrix fast */
        int** valid_mov_right;
        int** valid_mov_left;
        int** valid_mov_up;
        int** valid_mov_down;

        if (x+1 < size && (start_x != x+1 || start_y != y) && this->pieces[y][x+1].is_void()) {
            int height_diff = abs(this->board_height[y][x]-this->board_height[y][x+1]);
            if (height_diff <= 2 && height_diff+1 <= move_left) {
                valid_mov[y][x+1] = height_diff+1;
                valid_mov_right = valid_movement(start_x, start_y, x+1, y, move_left-1-height_diff);
                valid_mov_right[y][x] = 0;
                add_height(valid_mov_right, size, height_diff+1);
            } else {
                valid_mov_right = valid_movement(-1, -1, -1, -1, -1); /* Used to get a matrix fast */
            }
        } else {
            valid_mov_right = valid_movement(-1, -1, -1, -1, -1); /* Used to get a matrix fast */
        }

        if (x-1 >= 0 && (start_x != x-1 || start_y != y) && this->pieces[y][x-1].is_void()) {
            int height_diff = abs(this->board_height[y][x]-this->board_height[y][x-1]);
            if (height_diff <= 2 && height_diff+1 <= move_left) {
                valid_mov[y][x-1] = height_diff+1;
                valid_mov_left = valid_movement(start_x, start_y, x-1, y, move_left-1-height_diff);
                valid_mov_left[y][x] = 0;
                add_height(valid_mov_left, size, height_diff+1);
            } else {
                valid_mov_left = valid_movement(-1, -1, -1, -1, -1); /* Used to get a matrix fast */
            }
        } else {
            valid_mov_left = valid_movement(-1, -1, -1, -1, -1); /* Used to get a matrix fast */
        }
        
        if (y+1 < size && (start_x != x || start_y != y+1) && this->pieces[y+1][x].is_void()) {
            int height_diff = abs(this->board_height[y][x]-this->board_height[y+1][x]);
            if (height_diff <= 2 && height_diff+1 <= move_left) {
                valid_mov[y+1][x] = height_diff+1;
                valid_mov_down = valid_movement(start_x, start_y, x, y+1, move_left-1-height_diff);
                valid_mov_down[y][x] = 0;
                add_height(valid_mov_down, size, height_diff+1);
            } else {
                valid_mov_down = valid_movement(-1, -1, -1, -1, -1); /* Used to get a matrix fast */
            }
        } else {
            valid_mov_down = valid_movement(-1, -1, -1, -1, -1); /* Used to get a matrix fast */
        }

        if (y-1 >= 0 && (start_x != x || start_y != y-1) && this->pieces[y-1][x].is_void()) {
            int height_diff = abs(this->board_height[y][x]-this->board_height[y-1][x]);
            if (height_diff <= 2 && height_diff+1 <= move_left) {
                valid_mov[y-1][x] = height_diff+1;
                valid_mov_up = valid_movement(start_x, start_y, x, y-1, move_left-1-height_diff);
                valid_mov_up[y][x] = 0;
                add_height(valid_mov_up, size, height_diff+1);
            } else {
                valid_mov_up = valid_movement(-1, -1, -1, -1, -1); /* Used to get a matrix fast */
            }
        } else {
            valid_mov_up = valid_movement(-1, -1, -1, -1, -1); /* Used to get a matrix fast */
        }

        if (this->pieces[start_y][start_x].is_explorer() && x == start_x && y == start_y) {
            for (int i = -2; i < 3; i++) {
                for (int j = -2; j < 3; j++) {
                    if (abs(i)+abs(j) == 2 && y+i >= 0 && y+i < size && x+j >= 0 && x+j < size && this->pieces[y+i][x+j].is_void()) {
                        valid_mov_explorer[y+i][x+j] = -1; /* Special */
                    }
                }
            }
        }

        min_matrix(valid_mov, valid_mov_right, size);
        min_matrix(valid_mov, valid_mov_left, size);
        min_matrix(valid_mov, valid_mov_down, size);
        min_matrix(valid_mov, valid_mov_up, size);
        min_matrix(valid_mov, valid_mov_explorer, size);

        for (int i = 0; i < size; i++) {
            delete[] valid_mov_explorer[i];
            delete[] valid_mov_right[i];
            delete[] valid_mov_left[i];
            delete[] valid_mov_up[i];
            delete[] valid_mov_down[i]; 
        }
        delete[] valid_mov_explorer;
        delete[] valid_mov_right;
        delete[] valid_mov_left;
        delete[] valid_mov_up;
        delete[] valid_mov_down;

        valid_mov[start_y][start_x] = size;
    }

    return valid_mov;
}

void Map::exchange_piece(int x1, int y1, int x2, int y2) {
    Piece temp = this->pieces[y2][x2];
    this->pieces[y2][x2] = this->pieces[y1][x1];
    this->pieces[y1][x1] = temp;
}

int** Map::get_pieces_pos_of_player(int player) {
    /* matrix of pieces position */
    int nb_of_pieces = 6;
    int nb_of_dim = 2;
    int** pieces_pos = new int*[nb_of_pieces]();
    for (int i = 0; i < nb_of_pieces; i++) {
        pieces_pos[i] = new int[nb_of_dim]();
        for (int j = 0; j < nb_of_dim; j++) {
            pieces_pos[i][j] = -1; //not valid
        }
    }

    int ind = 0;
    for (int i = 0; i < this->board_size; i++) {
        for (int j = 0; j < this->board_size; j++) {
            if (this->pieces[i][j].get_owner() == player) {
                pieces_pos[ind][0] = j; /* x */
                pieces_pos[ind][1] = i; /* y */
                ind += 1;
            }
        }
    }

    return pieces_pos;
}

Piece Map::get_piece(int x, int y) {
    return this->pieces[y][x];
}

int Map::compute_strength(int x, int y, int player, bool attacker, int height_advantage, int move_used) {
    int strength = get_piece(x, y).get_base_pwr();

    if (attacker) {
        strength += height_advantage; /* Compute this before hand 0 if none, -1 if lower, +1 if higher */
        strength += x+1 < this->board_size && !get_piece(x+1, y).is_void() && get_piece(x+1, y).get_owner() == player ? get_piece(x+1, y).get_base_pwr() : 0;
        strength += x-1 >= 0 && !get_piece(x-1, y).is_void() && get_piece(x-1, y).get_owner() == player ? get_piece(x-1, y).get_base_pwr() : 0;
        strength += y+1 < this->board_size && !get_piece(x, y+1).is_void() && get_piece(x, y+1).get_owner() == player ? get_piece(x, y+1).get_base_pwr() : 0;
        strength += y-1 >= 0 && !get_piece(x, y-1).is_void() && get_piece(x, y-1).get_owner() == player ? get_piece(x, y-1).get_base_pwr() : 0;
        strength += move_used == 4 && get_piece(x, y).is_vanguard() ? 1 : 0; /* The special move */
    } else {
        strength += x+1 < this->board_size && !get_piece(x+1, y).is_void() && get_piece(x+1, y).get_owner() == player ? 1 : 0;
        strength += x-1 >= 0 && !get_piece(x-1, y).is_void() && get_piece(x-1, y).get_owner() == player ? 1 : 0;
        strength += y+1 < this->board_size && !get_piece(x, y+1).is_void() && get_piece(x, y+1).get_owner() == player ? 1 : 0;
        strength += y-1 >= 0 && !get_piece(x, y-1).is_void() && get_piece(x, y-1).get_owner() == player ? 1 : 0;
    }

    return strength;
}

bool Map::valid_attack(int x, int y, int a, int b, int player) {

    int other_player = 1 - player; /* Player is assumed to be 0 or 1 */
    int defender_str = compute_strength(a, b, other_player, false, 0, 0);

    Piece save_piece = this->pieces[b][a];
    this->pieces[b][a] = Piece("Void", ' ',-1 , -1, -1, "Not a piece");

    int** move_map = valid_movement(x, y, x, y, this->pieces[y][x].get_base_mvt());

    if (move_map[b][a] > this->pieces[y][x].get_base_mvt()) {
        return false;
    }

    exchange_piece(x, y, a, b);

    int height_advantage = 0;
    if (this->board_height[y][x] > this->board_height[b][a]) {
        height_advantage = 1;
    } else if (this->board_height[y][x] < this->board_height[b][a]) {
        height_advantage = -1;
    }

    int attacker_str = compute_strength(a, b, player, true, height_advantage, move_map[b][a]);

    for (int i = 0; i < this->board_size; i++) {
        delete[] move_map[i];
    }
    delete[] move_map;

    exchange_piece(x, y, a, b);
    this->pieces[b][a] = save_piece;

    return attacker_str >= defender_str;
}


/* EOF */