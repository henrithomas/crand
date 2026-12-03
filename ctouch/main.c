#include <stdio.h>
#include <stdlib.h>
int main(int argc, char *argv[])
{
    if (argc == 1){
        printf("ctouch: provide a file name to create\n");
        return EXIT_SUCCESS;
    }
    if (argc > 2) {
       fprintf(stderr, "Too many arguments.\nUsage: %s <file-name>\n", argv[0]);
       return EXIT_FAILURE;
    }

    FILE *f = fopen(argv[1], "w");

    if (f == NULL) {
        fprintf(stderr, "Failed to create file: %s", argv[1]);
        return EXIT_FAILURE;
    }

    fclose(f);
    return EXIT_SUCCESS;
}

