// intrusive linked list pattern 
// https://www.data-structures-in-practice.com/intrusive-linked-lists/ 
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdalign.h>
#include <stddef.h>

typedef struct Clink {
    struct Clink *next;
    struct Clink *prev;
} Clink;


typedef struct Book {
    int pages; 
    int year;
    char author[50];
    char title[100];
    Clink clink_nodes;
} Book;

#define CLINK_HEAD_INIT(name) { &(name) } &(name) }

#define CLINK_ENTRY(ptr, type, member) ({       \
    void *vptr = (void *)(ptr);                 \
    ((type *)(vptr - offsetof(type, member)));  \
})

void clink_init(Clink *head) {
    head->next = head;
    head->prev = head;
}

void clink_add(Clink *new, Clink *head) {
    new->next = head->next;
    new->prev = head;
    head->next->prev = new;
    head->next = new;
}

void clink_pop(Clink *head) {
    if (head->next == NULL) {
        head->next = head;
    }

    Clink *temp = head->next;
    head->next = temp->next;
    temp->next->prev = head;
    temp->next = NULL;
    temp->prev = NULL;
}

void clink_insert_node(Clink *new, Clink *prev, Clink *curr) {
    prev->next = new;
    new->prev = prev;
    new->next = curr;
    curr->prev = new;
}

void clink_delete_node(Clink *del, Clink *prev, Clink *next) {
    prev->next = next;
    next->prev = prev;
    del->next = NULL; del->prev = NULL;
}

void clink_insert(Clink *head, Clink *new, int idx) {
    int n = 0;

    while (n < idx) { 
        head = head->next;
        if (head == NULL) break;
        n++;
    }

    if (head == NULL) { 
        printf("could not insert at index: %d", idx);
        return;
    }

    clink_insert_node(new, head->prev, head);
}

void clink_delete(Clink *head, int idx) {
    int n = 0;
    
    while (n < idx) {
        head = head->next;
        n++;
    }
    
    clink_delete_node(head, head->prev, head->next);
}

int main(void) {
    int books_count = 10;
    Book barr[10];

    Book b1 = {.pages = 100, .year = 2000, .author = "jesse", .title = "memoire"};

    for (int i = 0; i < books_count; i++) {
        barr[i].pages = 200 + i; 
        barr[i].year = 1960 + i;
        snprintf(barr[i].title, sizeof barr[i].title, "book-%d", i);
        snprintf(barr[i].author, sizeof barr[i].author, "author-%d", i);
    }

    for (int i = 0; i < books_count; i++) {
        printf("[%d] book -> %p, %s, %s\n", i, &barr[i].clink_nodes, barr[i].title, barr[i].author);
    }
    
    // Clink clink_head = CLINK_HEAD_INIT(clink_head)
    Clink clink_head;
    printf("clink head -> %p\n", &clink_head);
    clink_init(&clink_head);
    
    for (int i = 0; i < books_count; i++) {
        clink_add(&barr[i].clink_nodes, &clink_head);
    }
    //clink_head.next = &barr[0].clink_items;

    //barr[0].clink_nodes.next = &barr[1].clink_nodes;
    
    printf("book struct offset of clink: %zu\n", offsetof(Book, clink_nodes));

    Book *pb0 = CLINK_ENTRY(clink_head.next, Book, clink_nodes);
    printf("extracted book entry (head, next) -> %p: %s, %s, %d, %d\n", pb0, pb0->title, pb0->author, pb0->pages, pb0->year);

    Book *pb4 = CLINK_ENTRY(barr[3].clink_nodes.next, Book, clink_nodes);
    printf("extracted book entry (index 3, next) -> %p: %s, %s, %d, %d\n", pb4, pb4->title, pb4->author, pb4->pages, pb4->year);

    for (int i = books_count - 1; i >= 0; i--) {
        Book *pbi = CLINK_ENTRY(&barr[i].clink_nodes, Book, clink_nodes);
        printf("extracted book entry (index %d) -> %p: %s, %s, %d, %d\n", i, pbi, pbi->title, pbi->author, pbi->pages, pbi->year);
    }

    printf("\nbooks extracted from nodes\n");

    Clink *curr = clink_head.next;

    for (int i = 0; i < books_count + 5; i++) {
        if (curr == &clink_head) {
            printf("clink head -> %p\n", curr);
        }
        else {
            Book *pb = CLINK_ENTRY(curr, Book, clink_nodes);
            printf("extracted book entry -> %p: %s, %s, %d, %d\n", pb, pb->title, pb->author, pb->pages, pb->year);
        }
        curr = curr->next;
    }


    printf("\nbooks extracted from nodes (reverse)\n");
    Clink *curr_rev = clink_head.prev;

    for (int i = 0; i < books_count + 5; i++) {
        if (curr_rev == &clink_head) {
            printf("clink head -> %p\n", curr_rev);
        }
        else {
            Book *pb = CLINK_ENTRY(curr_rev, Book, clink_nodes);
            printf("extracted book entry -> %p: %s, %s, %d, %d\n", pb, pb->title, pb->author, pb->pages, pb->year);
        }
        curr_rev = curr_rev->prev;
    }
}
