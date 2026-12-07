/* Main file */

#include <iostream>
#include <string>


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

/* In pseudo code for now
void main_loop(map) {
    turn_of_player = ?
    player_x_AI = ?
    player_y_AI = ?
    
    winner = -1

    while(winner = -1) {
        get a list of playable piece
        select playable piece
        move the piece in a valid position
        compute dmg if needed
        apply special rule
        update everything

        winner = winner?();
    }
}
*/

int main() {

    std::string starter_menu[3] = {"Start a game","Rulebook","Exit"};

    int choice = menu("Starter Menu",starter_menu , 3);

    std::cout << "You choosed : " << starter_menu[choice] << std::endl;

    return 0;
}

/* EOF */