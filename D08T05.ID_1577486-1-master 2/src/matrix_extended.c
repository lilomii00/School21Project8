#include <stdio.h>
#include <stdlib.h>

#define MAX_STATIC 100

typedef struct {
    int **data;
    int rows;
    int cols;
    int alloc_type;
} Matrix;

// Функции для разных способов выделения памяти
int alloc_static(Matrix *m);
int alloc_dynamic_one_malloc(Matrix *m);
int alloc_dynamic_array_of_pointers(Matrix *m);
int alloc_dynamic_one_malloc_with_pointers(Matrix *m);

// Общие функции
int input_size(int *rows, int *cols);
int input_matrix(Matrix *m);
void output_matrix(Matrix *m);
void free_matrix(Matrix *m);
void find_row_max(Matrix *m, int *row_max);
void find_col_min(Matrix *m, int *col_min);
void output_arrays(int *arr, int size, const char* name);

int main() {
    Matrix m = {NULL, 0, 0, 0};
    int choice;
    
    // Ввод способа выделения памяти
    if (scanf("%d", &choice) != 1) {
        printf("n/a");
        return 0;
    }
    
    if (choice < 1 || choice > 4) {
        printf("n/a");
        return 0;
    }
    m.alloc_type = choice;
    
    // Ввод размеров
    if (input_size(&m.rows, &m.cols) == 0) {
        printf("n/a");
        return 0;
    }
    
    // Выделение памяти в зависимости от выбора
    int alloc_result = 0;
    switch (choice) {
        case 1:
            alloc_result = alloc_static(&m);
            break;
        case 2:
            alloc_result = alloc_dynamic_one_malloc(&m);
            break;
        case 3:
            alloc_result = alloc_dynamic_array_of_pointers(&m);
            break;
        case 4:
            alloc_result = alloc_dynamic_one_malloc_with_pointers(&m);
            break;
    }
    
    if (alloc_result == 0) {
        printf("n/a");
        free_matrix(&m);
        return 0;
    }
    
    // Ввод элементов матрицы
    if (input_matrix(&m) == 0) {
        printf("n/a");
        free_matrix(&m);
        return 0;
    }
    
    // Вывод матрицы
    output_matrix(&m);
    
    // Нахождение максимумов в строках и минимумов в столбцах
    int *row_max = (int*)malloc(m.rows * sizeof(int));
    int *col_min = (int*)malloc(m.cols * sizeof(int));
    
    if (row_max == NULL || col_min == NULL) {
        printf("n/a");
        free(row_max);
        free(col_min);
        free_matrix(&m);
        return 0;
    }
    
    find_row_max(&m, row_max);
    find_col_min(&m, col_min);
    
    // Вывод результатов
    for (int i = 0; i < m.rows; i++) {
        printf("%d", row_max[i]);
        if (i < m.rows - 1) {
            printf(" ");
        }
    }
    printf("\n");
    
    for (int i = 0; i < m.cols; i++) {
        printf("%d", col_min[i]);
        if (i < m.cols - 1) {
            printf(" ");
        }
    }
    
    // Освобождение памяти
    free(row_max);
    free(col_min);
    free_matrix(&m);
    
    return 0;
}

int input_size(int *rows, int *cols) {
    if (scanf("%d %d", rows, cols) != 2) return 0;
    if (*rows <= 0 || *cols <= 0) return 0;
    if (*rows > MAX_STATIC || *cols > MAX_STATIC) return 0;
    return 1;
}

int alloc_static(Matrix *m) {
    if (m->rows > MAX_STATIC || m->cols > MAX_STATIC) return 0;
    m->data = (int**)malloc(m->rows * sizeof(int*));
    if (m->data == NULL) return 0;
    
    for (int i = 0; i < m->rows; i++) {
        m->data[i] = (int*)malloc(m->cols * sizeof(int));
        if (m->data[i] == NULL) return 0;
    }
    return 1;
}

int alloc_dynamic_one_malloc(Matrix *m) {
    m->data = (int**)malloc(m->rows * sizeof(int*));
    if (m->data == NULL) return 0;
    
    int *all_data = (int*)malloc(m->rows * m->cols * sizeof(int));
    if (all_data == NULL) {
        free(m->data);
        return 0;
    }
    
    for (int i = 0; i < m->rows; i++) {
        m->data[i] = all_data + i * m->cols;
    }
    return 1;
}

int alloc_dynamic_array_of_pointers(Matrix *m) {
    m->data = (int**)malloc(m->rows * sizeof(int*));
    if (m->data == NULL) return 0;
    
    for (int i = 0; i < m->rows; i++) {
        m->data[i] = (int*)malloc(m->cols * sizeof(int));
        if (m->data[i] == NULL) return 0;
    }
    return 1;
}

int alloc_dynamic_one_malloc_with_pointers(Matrix *m) {
    m->data = (int**)malloc(m->rows * sizeof(int*));
    if (m->data == NULL) return 0;
    
    int *all_data = (int*)malloc(m->rows * m->cols * sizeof(int));
    if (all_data == NULL) {
        free(m->data);
        return 0;
    }
    
    for (int i = 0; i < m->rows; i++) {
        m->data[i] = all_data + i * m->cols;
    }
    return 1;
}

int input_matrix(Matrix *m) {
    for (int i = 0; i < m->rows; i++) {
        for (int j = 0; j < m->cols; j++) {
            if (scanf("%d", &m->data[i][j]) != 1) {
                return 0;
            }
        }
    }
    return 1;
}

void output_matrix(Matrix *m) {
    for (int i = 0; i < m->rows; i++) {
        for (int j = 0; j < m->cols; j++) {
            printf("%d", m->data[i][j]);
            if (j < m->cols - 1) {
                printf(" ");
            }
        }
        if (i < m->rows - 1) {
            printf("\n");
        }
    }
    printf("\n");
}

void free_matrix(Matrix *m) {
    if (m->data == NULL) return;
    
    switch (m->alloc_type) {
        case 1:
        case 3:
            for (int i = 0; i < m->rows; i++) {
                if (m->data[i] != NULL) free(m->data[i]);
            }
            free(m->data);
            break;
        case 2:
        case 4:
            if (m->data[0] != NULL) free(m->data[0]);
            free(m->data);
            break;
    }
    m->data = NULL;
}

void find_row_max(Matrix *m, int *row_max) {
    for (int i = 0; i < m->rows; i++) {
        int max_val = m->data[i][0];
        for (int j = 1; j < m->cols; j++) {
            if (m->data[i][j] > max_val) {
                max_val = m->data[i][j];
            }
        }
        row_max[i] = max_val;
    }
}

void find_col_min(Matrix *m, int *col_min) {
    for (int j = 0; j < m->cols; j++) {
        int min_val = m->data[0][j];
        for (int i = 1; i < m->rows; i++) {
            if (m->data[i][j] < min_val) {
                min_val = m->data[i][j];
            }
        }
        col_min[j] = min_val;
    }
}