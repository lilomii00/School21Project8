#include <stdio.h>
#include <stdlib.h>

int input(int **a, int *n);
void output(int *a, int n);
void sort(int *a, int n);
void free_memory(int **a);

int main()
{
    int n;
    int *data = NULL;
    
    if (input(&data, &n) == 0) {
        printf("n/a");
        free_memory(&data);
        return 0;
    }
    
    sort(data, n);
    output(data, n);
    
    free_memory(&data);
    return 0;
}

int input(int **a, int *n)
{
    int result;
    
    result = scanf("%d", n);
    if (result != 1) return 0;
    if (*n <= 0) return 0;
    
    *a = (int*)malloc(*n * sizeof(int));
    if (*a == NULL) return 0;
    
    for (int i = 0; i < *n; i++) {
        result = scanf("%d", &(*a)[i]);
        if (result != 1) {
            free_memory(a);  // ОСВОБОЖДАЕМ ПАМЯТЬ ПРИ ОШИБКЕ
            return 0;
        }
    }
    
    return 1;
}

void output(int *a, int n)
{
    for (int i = 0; i < n; i++) {
        printf("%d", a[i]);
        if (i < n - 1) {
            printf(" ");
        }
    }
}

void sort(int *a, int n)
{
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (a[j] > a[j + 1]) {
                int temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
    }
}

void free_memory(int **a)
{
    if (a != NULL && *a != NULL) {
        free(*a);
        *a = NULL;
    }
}