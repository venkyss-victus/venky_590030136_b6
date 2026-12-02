/*
Program 2: Read a Text File Character by Character

Write a C program to open notes.txt and display its contents character by
character using fgetc(). Count and display the number of characters, words,
and lines.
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
    FILE *fp = open_file("notes.txt", "r");
    if (!fp) return EXIT_FAILURE;

    size_t chars = 0, words = 0, lines = 0;
    int c, previous = '\n', in_word = 0;
    while ((c = fgetc(fp)) != EOF) {
        chars++;
        if (c == '\n') lines++;
        if (isspace(c)) in_word = 0;
        else if (!in_word) { words++; in_word = 1; }
        previous = c;
        if (putchar(c) == EOF) return done(fp, 0);
    }
    if (chars && previous != '\n') lines++;

    int status = done(fp, !ferror(fp));
    if (status == EXIT_SUCCESS)
        printf("\nCharacters: %zu\nWords: %zu\nLines: %zu\n", chars, words, lines);
    return status;
}
