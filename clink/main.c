#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdalign.h>

typedef struct ClinkNode {
    struct ClinkNode *next;
    void *data;
} ClinkNode;

typedef struct Clink {
    int count;
    struct ClinkNode *head;
    struct ClinkNode *tail;
} Clink;

int main(void) {
    printf("size of clink node: %zu (align %zu)\n", sizeof(ClinkNode), alignof(ClinkNode));
    printf("size of clink: %zu (align %zu)\n", sizeof(Clink), alignof(Clink));
    return EXIT_SUCCESS;
}
