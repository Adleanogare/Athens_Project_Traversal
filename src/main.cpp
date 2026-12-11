/* Main file */

#include <iostream>
#include <string>
#include "map.cpp"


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
    return output;
}


void show_rulebook() {
    std::cout << "See on https://www.traversalgame.com/rules" << std::endl;
    return;
}

/* In pseudo code for now */
void main_loop(Map& map) {
    int turn_of_player = 0;
    bool player_0_AI = true;
    bool player_1_AI = true;
    
    int winner = -1;
    int max_turn = 20;

    map.show();

    std::cout << "\n Starting map \n" << std::endl;

    while(max_turn >= 0 && map.nb_of_pieces_of_player(turn_of_player) > 0) {

        map.dumb_ai_play(turn_of_player);
        map.show();

        std::cout << "\nAI " << turn_of_player << " played ! " << 20-max_turn << "\n" << std::endl;

        turn_of_player = 1 - turn_of_player;
        max_turn -= 1;
    }
}


int main() {

    std::srand(time(0));

    Map::nb = 0;

    std::string starter_menu[3] = {"Start a game","Rulebook","Exit"};

    int choice = menu("Starter Menu",starter_menu , 3);

    std::cout << "You choosed : " << starter_menu[choice] << std::endl;

    if (choice == 0) {
        Map map = Map(10);
        map.spread_generation(1);
        map.cross_sym();
        Piece p1 = Explorer();
        p1.set_owner(0);
        map.put_Piece(p1, 0, 0);
        Piece p2 = Explorer();
        p2.set_owner(1);
        map.put_Piece(p2, 9, 9);
        
        main_loop(map);
    }

    std::cout << "END OF PROGRAMM" << std::endl;

    return 0;
}

/* EOF */