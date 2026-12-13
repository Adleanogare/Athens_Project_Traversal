/* A tool file for the project */

#include <cstdlib>

template<typename T>
T absolute (T a) {
    if (a < 0) 
        {return -a;} 
    return a;
} /* For fun if we decide to have height in some random comparable to number type */


void add_height(int** matrix, int n, int height) {
    /* Add a constant height to a n by n matrix */
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            matrix[i][j] += height;
        }
    }
}


void min_matrix(int** m1, int** m2, int n) {
    /* m1(i,j) <- min(m1(i,j), m2(i,j)) for matrix of size n by n */
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (m1[i][j] > m2[i][j]) {
                m1[i][j] = m2[i][j];
            }
        }
    }
}

int randint(int a, int b) {
    /* Random number between a and b included */
    return std::rand() % (b-a+1) + a;
}


template<typename T>
void free_matrix(T** matrix, int n) {
    /* matrix with n rows */
    for (int i = 0; i < n; i++) {
        delete[] matrix[i];
    }
    delete[] matrix;
}


template<typename T>
bool in_square_matrix(T x, T y, T size) {
    return 0 <= x && x < size && 0 <= y && y < size;
}


/* EOF */