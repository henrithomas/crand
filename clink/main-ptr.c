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

ClinkNode *clink_new_node(Clink *c, void *new_data) {
    ClinkNode *new_node = malloc(sizeof(ClinkNode));

    if (!new_node) {
        perror("clink node create");
        exit(EXIT_FAILURE);
    }

    new_node->data = new_data;
    new_node->next = NULL;
    
    return new_node;
}

void clink_free_node(ClinkNode *node) {
    printf("freeing node -> %p\n", node);
    free(node);
}

void clink_append(Clink *c, void *new_data) {
    ClinkNode *new_node = clink_new_node(c, new_data); 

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

void clink_prepend(Clink *c, void *new_data) {
    ClinkNode *new_head = clink_new_node(c, new_data);
    printf("prepending to head -> %p\n", new_head);
    new_head->next = c->head;
    c->head = new_head;
    c->count++;
}

void clink_pop(Clink *c) {
    if (c->head == NULL) return;
    
    // only one node, free data, then head and tail data, then set head and tail null
    if (c->head->next == NULL) {
        printf("popping head -> %p\n", c->head);
        clink_free_node(c->head);
        c->head = NULL;
        c->tail = NULL;
        c->count--;
        return;
    }

    ClinkNode *temp = NULL;
    ClinkNode *prev = NULL;

    temp = c->head->next;
    prev = c->head;

    while (temp->next != NULL) {
        prev = temp;
        temp = temp->next;
    }

    printf("popping node -> %p\n", temp);
    clink_free_node(temp);
    
    prev->next = NULL;
    c->tail = prev;
    c->count--;
}

void clink_insert(Clink *c, int idx, void *new_data) {
    printf("inserting at index: %d\n", idx);

    if (c->head == NULL || idx > c-> count - 1 || idx < 0) return;

    if (idx == 0) {
        clink_prepend(c, new_data);
        return;
    }

    if (idx == c->count - 1) {
        clink_append(c, new_data);
        return;
    }

    ClinkNode *temp = c->head->next;
    ClinkNode *prev = c->head;

    for (int i = 1; i < idx; i++) {
        prev = temp;
        temp = temp->next;
    }
    
    ClinkNode *new_node = clink_new_node(c, new_data);
    prev->next = new_node;
    new_node->next = temp;

    c->count++;
}

void clink_delete(Clink *c, int idx) {
    printf("deleting at index: %d\n", idx);

    if (c->head == NULL || idx > c->count - 1 || idx < 0) return;

    if (idx == 0) {
        ClinkNode *temp = c->head;
        c->head = c->head->next;
        clink_free_node(temp);
        c->count--;
        return;
    } 

    if (idx == c->count - 1) { 
        clink_pop(c);
        return;
    }

    ClinkNode *temp = c->head->next;
    ClinkNode *prev = c->head;
    // go to node at given index, temp is already at index 1
    for (int i = 1; i < idx; i++) {
        prev = temp;
        temp = temp->next;
    }
    
    prev->next = temp->next;
    clink_free_node(temp);
    c->count--;
}

void clink_free(Clink *c) {
    ClinkNode *chead = c->head;
    ClinkNode *temp = c->head;

    while (temp) {
        chead = chead->next;
        clink_free_node(temp);
        temp = chead;
    }
}

void clink_print(Clink *c) {
    ClinkNode *chead = c->head;
    while(chead) {
        printf("clink node address: %p\n", (void *)chead);
        chead = chead->next;
    }
}

void clink_floats_print(Clink *c) {
    printf("\n");
    ClinkNode *float_node = c->head; 
    while (float_node) {
        float px = *((float *)float_node->data);
        printf("clink node (float): %f\n", px);
        float_node = float_node->next;
    }
}

void clink_books_print(Clink *c) {
    printf("\n");
    ClinkNode *book_node = c->head;
    while(book_node) {
        Book b = *((Book *)book_node->data);
        printf("clink node (book): {%s, %s, %d, %d}\n", b.title, b.author, b.year, b.pages);

        book_node = book_node->next;
    }
}

int main(void) {
    printf("size of clink node: %zu (align %zu)\n", sizeof(ClinkNode), alignof(ClinkNode));
    printf("size of clink: %zu (align %zu)\n\n", sizeof(Clink), alignof(Clink));
    
    printf("\n\n--- float clink ---\n\n");
    Clink *clink = clink_init(sizeof(float));

    int float_count = 10;
    float farr[10];

    printf("clink init (float)\ncount: %d\tnode size: %zu\n", clink->count, clink->node_size);

    for (int i = 0; i < float_count; i++) {
        farr[i] = 1.5 * i;
    }

    for (int i = 0; i < float_count; i++) {
        clink_append(clink, &farr[i]);
    }

    float y = 5.678;
    clink_prepend(clink, &y);
    printf("clink size: %d\n\n", clink->count);

    clink_print(clink);

    clink_floats_print(clink);

    printf("\nclink head: %p\tclink tail: %p\n", clink->head, clink->tail);

    float z = 7.891;
    clink_insert(clink, 1, &z);
    //clink_pop(clink);
    //clink_delete(clink, 1);

    clink_print(clink);

    clink_floats_print(clink);

    printf("\nclink head: %p\tclink tail: %p\n", clink->head, clink->tail);

    clink_free(clink);

    // testing clink with books struct
    printf("\n\n--- book clink ---\n\n");
    Clink *clink_books = clink_init(sizeof(Book));
    
    int books_count = 10;
    Book barr[10];

    Book b1 = {.pages = 100, .year = 2000, .author = "jesse", .title = "memoire"};
    clink_append(clink_books, &b1);

    for (int i = 0; i < books_count; i++) {
        barr[i].pages = 200 + i; 
        barr[i].year = 1960 + i;
        snprintf(barr[i].title, sizeof barr[i].title, "book-%d", i);
        snprintf(barr[i].author, sizeof barr[i].author, "author-%d", i);
    }

    for (int i = 0; i < books_count; i++) {
        clink_append(clink_books, &barr[i]);
    }

    clink_books_print(clink_books);

    printf("clink books size: %d\n\n", clink_books->count);
    printf("\nclink books head: %p\tclink books tail: %p\n", clink_books->head, clink_books->tail);

    clink_pop(clink_books);
    clink_delete(clink_books, 4);

    Book b_insert = {.pages = 1000, .year = 2000, .author = "insert", .title="insert book"};
    clink_insert(clink_books, 5, &b_insert);
    clink_insert(clink_books, 0, &b_insert);
    Book b_insert2 = {.pages = 3000, .year = 2010, .author = "insert", .title="insert book (end)"};
    clink_insert(clink_books, clink_books->count - 1, &b_insert2);

    clink_books_print(clink_books);

    printf("clink books size: %d\n\n", clink_books->count);
    printf("\nclink books head: %p\tclink books tail: %p\n", clink_books->head, clink_books->tail);

    clink_free(clink_books);

    return 0;
}
