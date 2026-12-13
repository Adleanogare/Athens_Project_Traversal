/* Main file */

#include <iostream>
#include <ostream>
#include <string>
#include "map.cpp"
#include "exceptions.cpp"


//TODO : make the code fail safe with assertion and more error handling
//TODO : update the readme.md
//TODO : make and use more tools for less redudancy in the code


int menu(std::string menu_name = "Debug", std::string* options = nullptr, int n = 0) {

    std::cout << "--------------------------------------------------" << std::endl;
    std::cout << menu_name << std::endl;
    std::cout << "--------------------------------------------------" << std::endl;
    for (int i = 0; i < n; i++) {
        std::cout << i << " : " << options[i] << std::endl;
    }
    std::cout << "--------------------------------------------------" << std::endl;

    int output;
    std::cin >> output;
    std::cin.clear ();    // Restore input stream to working state
    std::cin.ignore ( 100 , '\n' ); // Cleaning
    return output;
}


void show_rulebook() {
    std::cout << "See on https://www.traversalgame.com/rules" << std::endl;
    return;
}


void parse_action(std::string s, int* x, int* y, int* a, int* b, bool* attack) {
    /* The input should be in the form of : "A x/y a/b" */
    std::cout << s << std::endl;
    if ((s[0] == 'A' || s[0] == 'M') && s[1] == ' ' && s[3] == '/' && s[5] == ' ' && s[7] == '/') {
        *attack = s[0] == 'A' ? true : false;
        *x = s[2]-'A';
        *y = s[4]-'A';
        *a = s[6]-'A';
        *b = s[8]-'A';
    } else {
        throw ParsingException("Incorrect input."); 
    }
}


int score_piece(Piece* piece, int* score_p0, int* score_p1) {
    /* Update the scores of player when scoring a piece and return a possible winner */
    int player = piece->get_owner();
    std::cout << "Player who scored " << player << std::endl;

    if (*score_p0 == 0 && *score_p1 == 0 && piece->is_sentinel()) {
        /* The special rule of the sentinel apply ! */
        return player;
    }

    if (*score_p0 == 0 && *score_p1 == 0) {
        *score_p0 += player == 0 ? piece->get_base_pwr() : 0;
        *score_p1 += player == 1 ? piece->get_base_pwr() : 0;
        return -1; /* First piece scored */
    }

    /* The second piece scored will decide of the winner */
    *score_p0 += player == 0 ? piece->get_base_pwr() : 0;
    *score_p1 += player == 1 ? piece->get_base_pwr() : 0;

    if (*score_p0 > *score_p1) {
        return 0;
    } else if (*score_p0 < *score_p1) {
        return 1;
    }
    return 2; /* Draw */
}

void dumb_turn(Map* map, int turn_of_player, int* winner, int* score_p0, int* score_p1) {
    int nb_of_pieces = map->nb_of_pieces_of_player(turn_of_player);
    int** playable_piece = map->get_pieces_pos_of_player(turn_of_player);

    int ennemy = 1-turn_of_player; /* assuming player = 0 or 1 */
    int nb_of_pieces_ennemy = map->nb_of_pieces_of_player(ennemy);
    int** ennemy_pieces = map->get_pieces_pos_of_player(ennemy);

    int play_piece = randint(0, nb_of_pieces-1);

    int x = playable_piece[play_piece][0]; 
    int y = playable_piece[play_piece][1];

    int a = -1;
    int b = -1;

    for (int i = 0; i < nb_of_pieces_ennemy; i++) {
        if (map->valid_attack(x, y, ennemy_pieces[i][0], ennemy_pieces[i][1], turn_of_player)) {
            a = ennemy_pieces[i][0];
            b = ennemy_pieces[i][1];
        }
    }

    if (a != -1 && b != -1) { /* attack ! */
        map->set_piece(new Piece("Void", ' ',-1 , -1, -1, "Not a piece"), a, b);
        map->exchange_piece(x, y, a, b);
    } else {
        int move =  map->pieces[y][x]->get_base_mvt();
        int** valid_mov = map->valid_movement(x, y, x, y,move);

        a = randint(0, map->board_size-1);
        b = randint(0, map->board_size-1);

        for (int i = 0; i < 100000 && valid_mov[b][a] >= map->board_size; i++ ) {
            a = randint(0, map->board_size-1);
            b = randint(0, map->board_size-1);
        }

        if (valid_mov[b][a] >= map->board_size) {
            throw MyExceptions("failed to get to a random location");
        }

        if (turn_of_player * (map->board_size-1) == b && move - valid_mov[b][a] > 0) {
            *winner = score_piece(map->get_piece(x, y), score_p0, score_p1);
            map->set_piece(new Piece("Void", ' ',-1 , -1, -1, "Not a piece"), x, y);
        } else {
            map->exchange_piece(x, y, a, b);
        }

        free_matrix(valid_mov, map->board_size);
    }

    free_matrix(playable_piece, nb_of_pieces);
    free_matrix(ennemy_pieces, nb_of_pieces_ennemy);
}


void player_turn(Map* map, int turn_of_player, int* winner, int* score_p0, int* score_p1) {
    bool played = false;
    while (!played) {

        std::cout << "Input : ";
        std::string input; /* A x/y a/b  with x in alphabet x=! is for scoring A is for attack M is for Move*/
        int pos_x, pos_y;
        int target_x, target_y;
        bool attack_move;
        bool parsed = false;

        while (!parsed) {
            try {
                std::getline(std::cin, input);
                parse_action(input, &pos_x, &pos_y, &target_x, &target_y, &attack_move);
                parsed = true;
            } catch(ParsingException pe) {
                pe.show();
            }
        }

        if (!in_square_matrix(pos_x, pos_y, map->board_size) || !in_square_matrix(target_x, target_y, map->board_size)) {
            std::cout << "Incorrect position" << std::endl;
            continue;
        }

        if (map->get_piece(pos_x, pos_y)->get_owner() != turn_of_player) {
            std::cout << "The piece selected wasn't one of your own." << std::endl;
            continue;
        }

        if (attack_move) {
            if (map->get_piece(target_x, target_y)->get_owner() != 1-turn_of_player) {
                std::cout << "The piece selected wasn't one of the other player." << std::endl;
                continue;
            }
            
            if(map->valid_attack(pos_x, pos_y, target_x, target_y, turn_of_player)) {
                map->set_piece(new Piece("Void", ' ',-1 , -1, -1, "Not a piece"), target_x, target_y);
                map->exchange_piece(pos_x, pos_y, target_x, target_y);
                played = true;
            }
        } else {
            int move = map->get_piece(pos_x, pos_y)->get_base_mvt();
            int** vm = map->valid_movement(pos_x, pos_y, pos_x, pos_y, move);

            if (vm[target_y][target_x] <= move) {
                if (turn_of_player * (map->board_size-1) == target_y && move - vm[target_y][target_x] > 0) {
                    /* player 0 and target = 0 or palayer 1 and target = other side of board */
                    std::cout << "Score piece : y/n";
                    char input; /* A x/y a/b  with x in alphabet x=! is for scoring A is for attack M is for Move*/
                    std::cin >> input;
                    if (input == 'y') {
                        std::cin.clear ();    // Restore input stream to working state
                        std::cin.ignore ( 100 , '\n' ); // Cleaning
                        *winner = score_piece(map->get_piece(pos_x, pos_y), score_p0, score_p1);
                        map->set_piece(new Piece("Void", ' ',-1 , -1, -1, "Not a piece"), pos_x, pos_y);
                    } else if (input != 'n') {
                        free_matrix(vm, map->board_size);
                        std::cout << "Incorrect input." << std::endl;
                        continue;
                    } else {
                        map->exchange_piece(pos_x, pos_y, target_x, target_y);
                    }
                } else {
                    map->exchange_piece(pos_x, pos_y, target_x, target_y);
                }
            } else {
                std::cout << "Not enough movement to go to position." << std::endl;
                free_matrix(vm, map->board_size);
                continue;
            }
            free_matrix(vm, map->board_size);
            played = true;
        }
    }
}


/* In pseudo code for now */
int main_loop(Map& map, bool player_0_AI = true, bool player_1_AI = true) {
    int turn_of_player = 0;
    
    int winner = -1;
    int score_p0 = 0;
    int score_p1 = 0;

    int max_turn = 200;

    map.show();

    std::cout << "\n Starting map \n" << std::endl;

    while(max_turn >= 0 && map.nb_of_pieces_of_player(turn_of_player) > 0 && winner == -1) {

        std::cout << "Turn of player : " << turn_of_player << " !" << std::endl;
        if ((turn_of_player == 0 && player_0_AI) || (turn_of_player == 1 && player_1_AI)) {
            dumb_turn(&map, turn_of_player, &winner, &score_p0, &score_p1);
        } else {
            player_turn(&map, turn_of_player, &winner, &score_p0, &score_p1);
        }
        
        map.show();

        std::cout << "\nPlayer " << turn_of_player << " played ! Turn : " << 200-max_turn << std::endl;
        std::cout << "Score p0 " << score_p0 << " Score p1 " << score_p1 << "\n" << std::endl;

        turn_of_player = 1 - turn_of_player;
        max_turn -= 1;
    }

    if (winner != -1) {
        /* The winner is already defined */
        return winner;
    }

    if (map.nb_of_pieces_of_player(turn_of_player) == 0) {
        /* The player can't play -> Automatic loss */
        return 1-turn_of_player;
    }

    /* No more turn left */
    winner = score_piece(new Piece("Compute winner",'*',-1, 0,0, "Nothing"), &score_p0, &score_p1);
    return winner == -1 ? 2 : winner;
}


int main() {

    std::srand(time(0));

    Map::nb = 0;

    std::string starter_menu[3] = {"Start a game","Rulebook","Exit"};
    std::string ai_menu[4] = {"No AI","1 AI (player 0)","1 AI (player 1)", "2 AI"};

    while (true) {
        int choice = menu("Starter Menu",starter_menu , 3);
        std::cout << "You choosed : " << starter_menu[choice] << std::endl;

        if (choice == 0) {
            bool player_0_AI = false;
            bool player_1_AI = false;
            int choice = menu("Player choice",ai_menu , 4);
            std::cout << "You choosed : " << ai_menu[choice] << std::endl;
            switch (choice) {
                case 1: player_0_AI = true; break;
                case 2: player_1_AI = true; break;
                case 3: player_0_AI = true; player_1_AI = true; break;
                default: break;
            }

            Map map = Map(10);
            map.spread_generation(1);
            Map new_map = map.cross_sym();
            new_map.init_Pieces();


            int winner = main_loop(new_map, player_0_AI, player_1_AI);
            if (winner == 0) {
                std::cout << "Player 0 wins !" << std::endl;
            } else if (winner == 1) {
                std::cout << "Player 1 wins !" << std::endl;
            } else if (winner == 2) {
                std::cout << "Draw !" << std::endl;
            } else {
                std::cout << "Bug" << std::endl;
            }
        } else if (choice == 1) {
            show_rulebook();
        } else if (choice == 2) {
            std::cout << "END OF PROGRAMM" << std::endl;
            break;
        }
    }

    return 0;
}

/* EOF */