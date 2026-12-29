
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdalign.h>

typedef struct ClinkNode {
    struct ClinkNode *next;
    unsigned char data[];
} ClinkNode;

typedef struct Clink {
    int count;
    size_t node_size;
    struct ClinkNode *head;
    struct ClinkNode *tail;
} Clink;

typedef struct Book {
    int pages; 
    int year;
    char author[50];
    char title[100];
} Book;

Clink *clink_init(size_t node_size) {
    Clink *new_clink = malloc(sizeof(Clink));

    if (!new_clink) {
        perror("clink init");
        exit(EXIT_FAILURE);
    }
    
    new_clink->count = 0;
    new_clink->node_size = node_size;
    new_clink->head = NULL;
    new_clink->tail = NULL;

    return new_clink;
}

