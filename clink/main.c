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
    Clink clink_items;
} Book;

#define CLINK_HEAD_INIT(name) { &(name) }//, &(name) }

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

    Clink temp = head->next;
    head->next = temp->next;
    temp->next->prev = head;
    temp->next = NULL;
    temp->prev = NULL;
}

void clink_insert(Clink *head, int idx) {
}

void clink_delete(Clink *head, int idx) {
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
        printf("%s, %s\n", barr[i].title, barr[i].author);
    }
    
    // Clink clink_head = CLINK_HEAD_INIT(clink_head)
    Clink clink_head;

    clink_init(&clink_head);
    
    clink_head.next = &barr[0].clink_items;

    barr[0].clink_items.next = &barr[1].clink_items;
    
    printf("book struct offset of clink: %zu\n", offsetof(Book, clink_items));

    Book *pb = CLINK_ENTRY(barr[0].clink_items.next, Book, clink_items);
    printf("extracted book entry -> %p: %s, %s, %d, %d\n", pb, pb->title, pb->author, pb->pages, pb->year);
    
    Book *pb0 = CLINK_ENTRY(clink_head.next, Book, clink_items);
    printf("extracted book entry -> %p: %s, %s, %d, %d\n", pb0, pb0->title, pb0->author, pb0->pages, pb0->year);
}
