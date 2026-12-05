#include <stdio.h>
#include <stdlib.h>

typedef struct {
    size_t n;
    size_t capacity; 
    int *data;
} DynacInt;

DynacInt *dynacint_init(size_t c) {
    DynacInt *di = malloc(sizeof(DynacInt));
    if (di == NULL) return NULL;

    if (c == 0) c = 2;

    di->n = 0;
    di->capacity = c; 
    di->data = malloc(c * sizeof(int));

    if (di->data == NULL) {
        free(di);
        return NULL;
    }

    return di;
}

void dynacint_append(DynacInt *di, int val) {
    if (di->n == di->capacity) {
        di->capacity *= 2;

        printf("resizing array to %zu\n", di->capacity);
        int *tmp = realloc(di->data, di->capacity * sizeof(int));
        if (tmp == NULL)
        {
            // regrets
            size_t c_attempt = di->capacity;
            di->capacity = di->capacity / 2;

            fprintf(stderr,"failed to expand array to new capacity: %zu -> %zu\n", di->capacity, c_attempt);
            printf("array capacity reset\n");
        }
        di->data = tmp;
    }

    di->data[di->n] = val;
    di->n++;
}

void dynacint_print(DynacInt *di) {
    printf("int array - length %zu - capacity %zu\n", di->n, di->capacity);
    for (size_t i = 0; i < di->n; i++) {
        printf("%d ", di->data[i]);
    }
    printf("\n");
}

void dynacint_free(DynacInt *di) {
    free(di->data);
    free(di);
}

int main() {
    int capacity = 2;
    DynacInt *di = dynacint_init(capacity);
    
    for (int i = 0; i < 18; i++) {
        int x = i * 3;
        dynacint_append(di, x);
    }
    
    dynacint_print(di);
    dynacint_free(di);

    return 0;
}
