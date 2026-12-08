/* The terminal output */

#include "map.cpp"

#include <iostream>

int main() { /* Temporary main for tests */

    Map test_map = Map(10);
    test_map.spread_generation(8);
    test_map.show();

    int** res_exp = test_map.valid_movement(1,1,1,1,5);

    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            std::cout << res_exp[i][j] << "|" ;
        }
        std::cout << std::endl;
    }

    delete[] res_exp;

    return 0;
}

/* EOF */