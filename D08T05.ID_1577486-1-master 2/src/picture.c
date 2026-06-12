#include <stdio.h>

int main() {
    // Готовые массивы и матрицы
    int array_of_ones[5] = {1, 1, 1, 1, 1};
    int array_of_sevens[5] = {7, 7, 7, 7, 7};
    int array_of_sixes[5] = {6, 6, 6, 6, 6};
    int array_of_threes[5] = {3, 3, 3, 3, 3};
    
    int matrix_of_ones[5][5] = {
        {1, 1, 1, 1, 1},
        {1, 1, 1, 1, 1},
        {1, 1, 1, 1, 1},
        {1, 1, 1, 1, 1},
        {1, 1, 1, 1, 1}
    };
    
    int matrix_of_sevens[5][5] = {
        {7, 7, 7, 7, 7},
        {7, 7, 7, 7, 7},
        {7, 7, 7, 7, 7},
        {7, 7, 7, 7, 7},
        {7, 7, 7, 7, 7}
    };
    
    int matrix_of_sixes[5][5] = {
        {6, 6, 6, 6, 6},
        {6, 6, 6, 6, 6},
        {6, 6, 6, 6, 6},
        {6, 6, 6, 6, 6},
        {6, 6, 6, 6, 6}
    };
    
    int matrix_of_threes[5][5] = {
        {3, 3, 3, 3, 3},
        {3, 3, 3, 3, 3},
        {3, 3, 3, 3, 3},
        {3, 3, 3, 3, 3},
        {3, 3, 3, 3, 3}
    };
    
    // Создаём результирующую матрицу 20x20
    int result[20][20];
    
    // Заполняем всю матрицу
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            if (i < 5) {
                // Первые 5 строк — из matrix_of_ones
                if (j < 5) {
                    result[i][j] = matrix_of_ones[i][j];
                } else {
                    result[i][j] = array_of_ones[j % 5];
                }
            } else if (i < 10) {
                // Строки 5-9 — из matrix_of_sevens
                if (j < 5) {
                    result[i][j] = matrix_of_sevens[i - 5][j];
                } else {
                    result[i][j] = array_of_sevens[j % 5];
                }
            } else if (i < 15) {
                // Строки 10-14 — из matrix_of_sixes
                if (j < 5) {
                    result[i][j] = matrix_of_sixes[i - 10][j];
                } else {
                    result[i][j] = array_of_sixes[j % 5];
                }
            } else {
                // Строки 15-19 — из matrix_of_threes
                if (j < 5) {
                    result[i][j] = matrix_of_threes[i - 15][j];
                } else {
                    result[i][j] = array_of_threes[j % 5];
                }
            }
        }
    }
    
    // Выводим результирующую матрицу
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            printf("%d", result[i][j]);
            if (j < 19) {
                printf(" ");
            }
        }
        if (i < 19) {
            printf("\n");
        }
    }
    
    return 0;
}
