// intrusive linked list pattern 
// https://www.data-structures-in-practice.com/intrusive-linked-lists/ 
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdalign.h>
#include <stddef.h>

typedef struct Clink {
    struct Clink *next;
} Clink;


typedef struct Book {
    int pages; 
    int year;
    char author[50];
    char title[100];
    Clink clink_items;
} Book;

#define CLINK_ENTRY(ptr, type, member) ({       \
    void *vptr = (void *)(ptr);                 \
    ((type *)(vptr - offsetof(type, member)));  \
})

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

    for (int i = 0; i < books_count; i++)
    {
        printf("%s, %s\n", barr[i].title, barr[i].author);
    }
    
    barr[0].clink_items.next = &barr[1].clink_items;

    printf("book struct offset of clink: %zu\n", offsetof(Book, clink_items));

    Book *pb = CLINK_ENTRY(barr[0].clink_items.next, Book, clink_items);
    printf("extracted book entry -> %p: %s, %s, %d, %d\n", pb, pb->title, pb->author, pb->pages, pb->year);
}
