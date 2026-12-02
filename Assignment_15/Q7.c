/*
Program 7: Display File Statistics

Write a C program to read a text file and display the number of characters,
words, lines, digits, alphabets, spaces, and special characters.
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

static int input(const char *prompt, char *s, int size)
{
    fputs(prompt, stdout);
    fflush(stdout);
    if (!fgets(s, size, stdin)) return 0;
    size_t len = strlen(s);
    if (len && s[len-1] == '\n') s[--len] = '\0';
    else if (!feof(stdin)) {
        int c = getchar();
        if (c != '\n' && c != EOF) {
            while ((c = getchar()) != '\n' && c != EOF) {}
            return 0;
        }
    }
    if (len && s[len-1] == '\r') s[--len] = '\0';
    return len > 0;
}

static int bad_input(void)
{
    fputs("Invalid or incomplete input.\n", stderr);
    return EXIT_FAILURE;
}

int main(void)
{
    char name[256];
    if (!input("Text filename: ", name, sizeof name)) return bad_input();
    FILE *fp = open_file(name, "r");
    if (!fp) return EXIT_FAILURE;
    size_t digits = 0, letters = 0, spaces = 0, special = 0;

    size_t chars = 0, words = 0, lines = 0;
    int c, previous = '\n', in_word = 0;
    while ((c = fgetc(fp)) != EOF) {
        chars++;
        if (c == '\n') lines++;
        if (isspace(c)) in_word = 0;
        else if (!in_word) { words++; in_word = 1; }
        previous = c;
        if (isdigit(c)) digits++;
        else if (isalpha(c)) letters++;
        else if (c == ' ') spaces++;
        else if (!isspace(c)) special++;
    }
    if (chars && previous != '\n') lines++;

    int status = done(fp, !ferror(fp));
    if (status == EXIT_SUCCESS)
        printf("Characters: %zu\nWords: %zu\nLines: %zu\nDigits: %zu\n"
               "Alphabets: %zu\nSpaces: %zu\nSpecial characters: %zu\n",
               chars, words, lines, digits, letters, spaces, special);
    return status;
}
