#include <stdio.h>
#include <stdlib.h>

int input_matrix(int **a, int rows, int cols);
void output_matrix(int **a, int rows, int cols);
void free_matrix(int **a, int rows);
int** allocate_matrix(int rows, int cols);
void add_matrices(int **a, int **b, int **result, int rows, int cols);
void multiply_matrices(int **a, int **b, int **result, int rows1, int cols1, int cols2);
void transpose_matrix(int **a, int **result, int rows, int cols);

int main() {
    int operation;
    
    if (scanf("%d", &operation) != 1) {
        printf("n/a");
        return 0;
    }
    
    if (operation == 1) {
        int rows1, cols1, rows2, cols2;
        
        if (scanf("%d %d", &rows1, &cols1) != 2) {
            printf("n/a");
            return 0;
        }
        if (rows1 <= 0 || cols1 <= 0) {
            printf("n/a");
            return 0;
        }
        
        int **a = allocate_matrix(rows1, cols1);
        if (a == NULL) {
            printf("n/a");
            return 0;
        }
        if (input_matrix(a, rows1, cols1) == 0) {
            printf("n/a");
            free_matrix(a, rows1);
            return 0;
        }
        
        if (scanf("%d %d", &rows2, &cols2) != 2) {
            printf("n/a");
            free_matrix(a, rows1);
            return 0;
        }
        if (rows2 <= 0 || cols2 <= 0 || rows1 != rows2 || cols1 != cols2) {
            printf("n/a");
            free_matrix(a, rows1);
            return 0;
        }
        
        int **b = allocate_matrix(rows2, cols2);
        if (b == NULL) {
            printf("n/a");
            free_matrix(a, rows1);
            return 0;
        }
        if (input_matrix(b, rows2, cols2) == 0) {
            printf("n/a");
            free_matrix(a, rows1);
            free_matrix(b, rows2);
            return 0;
        }
        
        int **result = allocate_matrix(rows1, cols1);
        if (result == NULL) {
            printf("n/a");
            free_matrix(a, rows1);
            free_matrix(b, rows2);
            return 0;
        }
        
        add_matrices(a, b, result, rows1, cols1);
        output_matrix(result, rows1, cols1);
        
        free_matrix(a, rows1);
        free_matrix(b, rows2);
        free_matrix(result, rows1);
        
    } else if (operation == 2) {
        int rows1, cols1, rows2, cols2;
        
        if (scanf("%d %d", &rows1, &cols1) != 2) {
            printf("n/a");
            return 0;
        }
        if (rows1 <= 0 || cols1 <= 0) {
            printf("n/a");
            return 0;
        }
        
        int **a = allocate_matrix(rows1, cols1);
        if (a == NULL) {
            printf("n/a");
            return 0;
        }
        if (input_matrix(a, rows1, cols1) == 0) {
            printf("n/a");
            free_matrix(a, rows1);
            return 0;
        }
        
        if (scanf("%d %d", &rows2, &cols2) != 2) {
            printf("n/a");
            free_matrix(a, rows1);
            return 0;
        }
        if (rows2 <= 0 || cols2 <= 0 || cols1 != rows2) {
            printf("n/a");
            free_matrix(a, rows1);
            return 0;
        }
        
        int **b = allocate_matrix(rows2, cols2);
        if (b == NULL) {
            printf("n/a");
            free_matrix(a, rows1);
            return 0;
        }
        if (input_matrix(b, rows2, cols2) == 0) {
            printf("n/a");
            free_matrix(a, rows1);
            free_matrix(b, rows2);
            return 0;
        }
        
        int **result = allocate_matrix(rows1, cols2);
        if (result == NULL) {
            printf("n/a");
            free_matrix(a, rows1);
            free_matrix(b, rows2);
            return 0;
        }
        
        multiply_matrices(a, b, result, rows1, cols1, cols2);
        output_matrix(result, rows1, cols2);
        
        free_matrix(a, rows1);
        free_matrix(b, rows2);
        free_matrix(result, rows1);
        
    } else if (operation == 3) {
        int rows, cols;
        
        if (scanf("%d %d", &rows, &cols) != 2) {
            printf("n/a");
            return 0;
        }
        if (rows <= 0 || cols <= 0) {
            printf("n/a");
            return 0;
        }
        
        int **a = allocate_matrix(rows, cols);
        if (a == NULL) {
            printf("n/a");
            return 0;
        }
        if (input_matrix(a, rows, cols) == 0) {
            printf("n/a");
            free_matrix(a, rows);
            return 0;
        }
        
        int **result = allocate_matrix(cols, rows);
        if (result == NULL) {
            printf("n/a");
            free_matrix(a, rows);
            return 0;
        }
        
        transpose_matrix(a, result, rows, cols);
        output_matrix(result, cols, rows);
        
        free_matrix(a, rows);
        free_matrix(result, cols);
        
    } else {
        printf("n/a");
    }
    
    return 0;
}

int** allocate_matrix(int rows, int cols) {
    int **matrix = (int**)malloc(rows * sizeof(int*));
    if (matrix == NULL) return NULL;
    
    for (int i = 0; i < rows; i++) {
        matrix[i] = (int*)malloc(cols * sizeof(int));
        if (matrix[i] == NULL) {
            free_matrix(matrix, i);
            return NULL;
        }
    }
    return matrix;
}

int input_matrix(int **a, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (scanf("%d", &a[i][j]) != 1) {
                return 0;
            }
        }
    }
    return 1;
}

void output_matrix(int **a, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d", a[i][j]);
            if (j < cols - 1) {
                printf(" ");
            }
        }
        if (i < rows - 1) {
            printf("\n");
        }
    }
}

void free_matrix(int **a, int rows) {
    if (a == NULL) return;
    for (int i = 0; i < rows; i++) {
        if (a[i] != NULL) free(a[i]);
    }
    free(a);
}

void add_matrices(int **a, int **b, int **result, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[i][j] = a[i][j] + b[i][j];
        }
    }
}

void multiply_matrices(int **a, int **b, int **result, int rows1, int cols1, int cols2) {
    for (int i = 0; i < rows1; i++) {
        for (int j = 0; j < cols2; j++) {
            result[i][j] = 0;
            for (int k = 0; k < cols1; k++) {
                result[i][j] += a[i][k] * b[k][j];
            }
        }
    }
}

void transpose_matrix(int **a, int **result, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[j][i] = a[i][j];
        }
    }
}