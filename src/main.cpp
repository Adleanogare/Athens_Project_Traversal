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

int main() {

    std::string starter_menu[3] = {"Start a game","Rulebook","Exit"};

    int choice = menu("Starter Menu",starter_menu , 3);

    std::cout << "You choosed : " << starter_menu[choice] << std::endl;

    return 0;
}

/* EOF */