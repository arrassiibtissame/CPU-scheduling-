/* This is code developed by <Ibtissame Arrassi > */
#include "cmpe351.h"
#include <stdlib.h>
#include <stdio.h>

int
main(int argc, char *argv[])
{
    if (argc != 3) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }
    File *in=file_open(argv[1], "r");
    File *out=file_open(argv[2], "w");
    if (!in || !out ) {
        printf("Error opening files.\n");
        return 1;

    }
    file_colse(in);
    file_colse(out);
    return 0;
}
