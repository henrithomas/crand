// intrusive linked list pattern 
// https://www.data-structures-in-practice.com/intrusive-linked-lists/ 
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdalign.h>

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

