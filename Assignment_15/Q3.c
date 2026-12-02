/*
Program 3: Copy One Text File to Another

Write a C program to copy the contents of source.txt into destination.txt
using fgetc() and fputc(). Display the total number of characters copied.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>

static FILE *open_file(const char *name, const char *mode)
{
    FILE *fp = fopen(name, mode);
    if (!fp) perror(name);
    return fp;
}

static int close_file(FILE *fp)
{
    if (fclose(fp) == 0) return 1;
    perror("fclose");
    return 0;
}

static int done(FILE *fp, int ok)
{
    if (!ok) fputs("File operation failed.\n", stderr);
    int closed = close_file(fp);
    return ok && closed ? EXIT_SUCCESS : EXIT_FAILURE;
}

int main(void)
{
    FILE *source = open_file("source.txt", "r");
    if (!source) return EXIT_FAILURE;
    FILE *dest = open_file("destination.txt", "w");
    if (!dest) return done(source, 0);

    int c, ok = 1;
    size_t count = 0;
    while ((c = fgetc(source)) != EOF) {
        if (fputc(c, dest) == EOF) { ok = 0; break; }
        count++;
    }
    if (ferror(source)) ok = 0;
    if (!close_file(source)) ok = 0;
    int status = done(dest, ok);
    if (status == EXIT_SUCCESS) printf("Characters copied: %zu\n", count);
    return status;
}
