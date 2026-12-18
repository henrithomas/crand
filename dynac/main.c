#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    size_t n;
    size_t capacity; 
    int *data;
} DynacInt;

typedef struct {
    size_t n;
    size_t capacity; 
    size_t elem_size;
    void *data;
} Dynac;

typedef struct {
    int x;
    int y;
} Point;

// int dynamic array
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

void dynacint_pop(DynacInt *di) {
    di->data[(di->n - 1)] = 0;
    di->n--;

    if (di->capacity / di->n == 4) {
        di->capacity = di->capacity / 2;
        printf("resizing array to %zu\n", di->capacity);

        int *tmp = realloc(di->data, di->capacity * sizeof(int));
        if (tmp == NULL) {
           size_t c_attempt = di->capacity;
           di->capacity = di->capacity * 2; 

           fprintf(stderr, "failed to reduce array to new capacity: %zu -> %zu\n",di->capacity, c_attempt);
           printf("array capacit reset\n");
        }
        di->data = tmp;
    }
}

void dynacint_print(DynacInt *di) {
    printf("int array %p -> length %zu - capacity %zu\n", di->data, di->n, di->capacity);
    for (size_t i = 0; i < di->n; i++) {
        printf("%d ", di->data[i]);
    }
    printf("\n");
}

void dynacint_free(DynacInt *di) {
    printf("freeing int array - length: %zu\n", di->n);
    free(di->data);
    free(di);
}

// any data dynamic array
Dynac *dynac_init(size_t c, size_t elem_size) {
    Dynac *dyn = malloc(sizeof(Dynac));
    if (dyn == NULL) return NULL;

    if (c == 0) c = 2;

    dyn->n = 0;
    dyn->capacity = c; 
    dyn->elem_size = elem_size;
    dyn->data = malloc(c * elem_size); 

    if (dyn->data == NULL) {
        free(dyn);
        return NULL;
    }

    return dyn;
}

void *dynac_get(Dynac *dyn, size_t n) {
    char *data = dyn->data;
    return &data[n * dyn->elem_size];
}

void dynac_append(Dynac *dyn, void *val) {
    if (dyn->n == dyn->capacity) {
        dyn->capacity *= 2;

        printf("resizing array to %zu\n", dyn->capacity);
        void *tmp = realloc(dyn->data, dyn->capacity * dyn->elem_size);
        if (tmp == NULL) {
            // regrets
            size_t c_attempt = dyn->capacity;
            dyn->capacity = dyn->capacity / 2;

            fprintf(stderr,"failed to expand array to new capacity: %zu -> %zu\n", dyn->capacity, c_attempt);
            printf("array capacity reset\n");
        }
        dyn->data = tmp;
    }

    memcpy(dynac_get(dyn, dyn->n), val, dyn->elem_size);
    dyn->n++;
}

void dynac_pop(Dynac *dyn) {
    void *elem = dynac_get(dyn, dyn->n - 1);
    // memset elem to free
    memset(elem, 0, dyn->elem_size);
    printf("dynac element popped: %zu\n", dyn->n);
    dyn->n--;

    if (dyn->capacity / dyn->n == 4) {
        dyn->capacity = dyn->capacity / 2;
        printf("resizing dynac -> %zu\n", dyn->capacity);
        void *tmp = realloc(dyn->data, dyn->capacity * dyn->elem_size);
        if (tmp == NULL) {
            size_t c_attempt = dyn->capacity;
            dyn->capacity = dyn->capacity * 2;

            fprintf(stderr, "failed to reduce array to new capacity: %zu -> %zu\n", c_attempt, dyn->capacity);
            printf("array capacity reset\n");
        }
        dyn->data = tmp;
    }
}

void dynac_free(Dynac *dyn) {
    printf("freeing array - length: %zu\n", dyn->n);
    free(dyn->data);
    free(dyn);
}
int main() {
    int capacity = 2;

    printf("\ncreating dynac-int for int\n");
    DynacInt *di = dynacint_init(capacity);
    
    dynacint_print(di);

    for (int i = 0; i < 18; i++) {
        int x = i * 3;
        dynacint_append(di, x);
    }
    
    dynacint_print(di);
    
    for (int i = 0; i < 10; i++) {
        dynacint_pop(di);
    }
    
    dynacint_print(di);
    dynacint_free(di);

    printf("\ncreating dynac for float\n");
    Dynac *darr = dynac_init(capacity, sizeof(float));

    float x = 1.01, y = 12343.343, z = 57.345, a = 87.03;

    dynac_append(darr, &x);
    dynac_append(darr, &y);
    dynac_append(darr, &z);
    dynac_append(darr, &a);
    

    for (size_t i = 0; i < darr->n; i++) {
        printf("%f ", *(float *)dynac_get(darr, i));
    }
    printf("\n");

    dynac_free(darr);

    printf("\ncreating dynac for points\n");
    Dynac *point_array = dynac_init(capacity, sizeof(Point));

    Point pa = {.x = 1, .y = 2};
    Point pb = {.x = 3, .y = 4};
    Point pc = {.x = 5, .y = 6};

    dynac_append(point_array, &pa);
    dynac_append(point_array, &pb);
    dynac_append(point_array, &pc);

    for (int i = 0; i < 25; i++) {
        Point pi = {.x = i, .y = i * 2};
        dynac_append(point_array, &pi);
    }

    for (size_t i = 0; i < point_array->n; i++) {
        Point *p_point = (Point *)dynac_get(point_array, i);
        printf("point %p -> %d, %d\n", (void *)p_point, p_point->x, p_point->y);
    }

    for (int i = 0; i < 21; i++) {
        dynac_pop(point_array);
    }

    for (size_t i = 0; i < point_array->n; i++) {
        Point *p_point = (Point *)dynac_get(point_array, i);
        printf("point %p -> %d, %d\n", (void *)p_point, p_point->x, p_point->y);
    }

    dynac_free(point_array);

    return 0;
}
