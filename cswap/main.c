#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

typedef struct Point {
    int x;
    int y;
    int z;
} Point;

int main()
{
    void *p_addr[3];
    Point p_array[3];
    Point p1 = {.x = 1, .y = 2, .z = 3};
    Point p2 = {.x = 4, .y = 5, .z = 6};
    Point p3 = {.x = 7, .y = 8, .z = 9};

    p_array[0] = p1;
    p_addr[0] = &p_array[0];
    p_array[1] = p2;
    p_addr[1] = &p_array[1];
    p_array[2] = p3;
    p_addr[2] = &p_array[2];

    for (int i = 0; i < 3; i++) {
        printf("point -> (%p, %lu): %d, %d, %d\n", &p_array[i], (uintptr_t)&p_array[i], p_array[i].x, p_array[i].y, p_array[i].z);
    }
    printf("\n");

    for (int i = 0; i < 3; i++) {
        printf("point address: %p\n", p_addr[i]);
    }

    Point *p_test = (Point *)p_addr[0];
    printf("preswap point 0: %d, %d, %d\n", p_test->x, p_test->y, p_test->z);

    void *tmp = p_addr[0];
    p_addr[0] = p_addr[1];
    p_addr[1] = tmp;
    printf("address swap\n");
    for (int i = 0; i < 3; i++) {
        printf("point address: %p\n", p_addr[i]);
    }

    Point *p_test2 = (Point *)p_addr[0];
    printf("postswap point 0: %d, %d, %d\n", p_test2->x, p_test2->y, p_test2->z);

    return 0;
}
