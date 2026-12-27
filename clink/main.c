#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdalign.h>

typedef struct ClinkNode {
    void *data;
    struct ClinkNode *next;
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

ClinkNode *clink_new_node(void *new_data) {

}

void clink_append(Clink *c, void *new_data) {
    ClinkNode *new_node = malloc(sizeof(ClinkNode));

    if (!new_node) {
        perror("clink node create");
        exit(EXIT_FAILURE);
    }

    new_node->data = malloc(c->node_size);
    
    if (!new_node->data) {
        perror("clink node data create");
        exit(EXIT_FAILURE);
    }

    memcpy(new_node->data, new_data, c->node_size);
    new_node->next = NULL;

    if (c->head == NULL) {
        printf("setting initial node\n");
        c->head = new_node;
        c->tail = new_node;
        printf("head -> %p\ttail -> %p\n", c->head, c->tail);
    }
    else {
        printf("adding to tail -> %p\n", new_node);
        c->tail->next = new_node;
        c->tail = c->tail->next;
    }

    c->count++;
}

void clink_pop(Clink *c) {
    if (c->head == NULL) return;
    
    // only one node, free data, then head and tail data, then set head and tail null
    if (c->head->next == NULL) {
        printf("popping head -> %p\n", c->head);
        free(c->head->data);
        free(c->head);
        c->head = NULL;
        c->tail = NULL;
        return;
    }

    ClinkNode *tmp = NULL;
    ClinkNode *prev = NULL;

    tmp = c->head->next;
    prev = c->head;

    while (tmp->next != NULL) {
        prev = tmp;
        tmp = tmp->next;
    }

    printf("popping node -> %p\n", tmp);
    free(tmp->data);
    free(tmp);
    
    prev->next = NULL;
    c->tail = prev;
}

void clink_insert(Clink *c, int idx, void *new_data) {

}

void clink_delete(Clink *c, int idx) {
    printf("deleting at index: %d", idx);

    if (c->head == NULL || idx > c->count - 1 || idx < 0) return;

    if (idx == 0) {
        ClinkNode *temp = c->head;
        c->head = c->head->next;
        free(temp->data);
        free(temp);
    } 

    if (idx == c->count - 1) clink_pop(c);

    ClinkNode *temp = c->head->next;
    ClinkNode *prev = c->head;
    // go to node at given index
    for (int i = 0; i <= idx; i++) {
        prev = temp;
        temp = temp->next;
    }
}

void clink_prepend(Clink *c, void *new_data) {

}

void clink_free(Clink *c) {
    ClinkNode *chead = c->head;
    ClinkNode *tmp = c->head;

    while (tmp) {
        chead = chead->next;
        printf("freeing node %p\n",tmp);
        free(tmp->data);
        free(tmp);
        tmp = chead;
    }
}

void clink_print(Clink *c) {
    ClinkNode *chead = c->head;
    while(chead) {
        printf("clink node: %p\n", (void *)chead);
        chead = chead->next;
    }
}

int main(void) {
    printf("size of clink node: %zu (align %zu)\n", sizeof(ClinkNode), alignof(ClinkNode));
    printf("size of clink: %zu (align %zu)\n\n", sizeof(Clink), alignof(Clink));

    Clink *clink = clink_init(sizeof(float));

    printf("clink init (float)\ncount: %d\tnode size: %zu\n", clink->count, clink->node_size);

    for (int i = 0; i < 3; i++) {
        float x = 1.5 * i;
        clink_append(clink, &x);
    }
    printf("clink size: %d\n\n", clink->count);

    clink_print(clink);

    ClinkNode *chead = clink->head; 
    while (chead) {
        float px = *((float *)chead->data);
        printf("clink node (float): %f\n", px);
        chead = chead->next;
    }

    clink_pop(clink);
    
    clink_print(clink);

    printf("\n");
    ClinkNode *chead2 = clink->head; 
    while (chead2) {
        float px = *((float *)chead2->data);
        printf("clink node (float): %f\n", px);
        chead2 = chead2->next;
    }

    clink_free(clink);

    Book b1 = {.pages = 100, .year = 2000, .author = "jesse", .title = "memoire"};

    return 0;
}
