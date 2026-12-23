#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct Arg {
    int n;
    char *val;
    struct Arg *next;
} Arg;

Arg *create(int n_val, char *arg_val)
{
   Arg *new_arg = malloc(sizeof(Arg)); 
   if (!new_arg) exit(1);

   new_arg->n = n_val;

   new_arg->val = malloc(strlen(arg_val) + 1);
   if (!new_arg->val)
   {
        free(new_arg);
        exit(1);	
   }
   strcpy(new_arg->val, arg_val);
    new_arg->next = NULL;

   return new_arg;
}

Arg *insert_arg_start(Arg *head, int n_val, char *arg_val)
{
    Arg *new_head = create(n_val, arg_val);
    new_head->next = head;
    return new_head;
}

void insert_arg(Arg *head, int n_val, char *arg_val)
{
    while (head->next)
    {
        head = head->next;
    }
    head->next = create(n_val, arg_val);
}

void free_args(Arg *head)
{
    Arg *tmp = head;
    while (tmp)
    {
        head = head->next;
        printf("freeing node: %d\n", tmp->n);
        free(tmp->val);
        free(tmp);
        tmp = head;
    }
}

void print_args(Arg *head)
{
    while (head)
    {
        printf("arg node %d, %s\n", head->n, head->val);
        head = head->next;
    }
}

int main(int argc, char * argv[]) 
{ 
    printf("Total arguments: %d\n", argc);
    
    if (argc == 1) {
        printf("Program name: %s\n", argv[0]);
        return 0;
    }
    
    Arg *head = create(0, argv[0]);

    for (int i = 1; i < argc; i++) {
        printf("Argument %d: %s, %p\n", i, argv[i], argv[i]);
        insert_arg(head, i, argv[i]);
    }
    
    char *root_str = "ROOT NODE";
    char *list_bgn = "beginning node";

    head = insert_arg_start(head, -1, root_str);
    head = insert_arg_start(head, -2, root_str);


    if (argc >= 2)
    {
        print_args(head);
    }
    free_args(head); 
    return 0;
}
