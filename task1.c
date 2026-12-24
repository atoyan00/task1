#include <stdio.h>
#include <stdlib.h>

int *push(int *arr, size_t size, int value);

int main() {
    int *arr = NULL;
    size_t size = 0;

    for (int i = 0; i < 1000; i++) {
        int *tmp = push(arr, size, i - 500);
        if (!tmp) {
            free(arr);
            return 1;
        }
        arr = tmp;
        size++;
    }

    for (size_t i = 0; i < size; i++) {
        if (arr[i] != (int)i - 500) {
            printf("fail on %zu\n", i);
            free(arr);
            return 1;
        }
    }

    printf("ok: %zu\n", size);
    free(arr);
    return 0;
}

int *push(int *arr, size_t size, int value) {
    int *next = malloc((size + 1) * sizeof(int));
    if (!next) return NULL;
    for (size_t i = 0; i < size; i++) {
        next[i] = arr[i];
    }
    next[size] = value;
    free(arr);
    return next;
}
