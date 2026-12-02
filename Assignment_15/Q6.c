/*
Program 6: Search and Replace Text in a File

Write a C program to search for a given word in input.txt and replace it
with another word. Store the modified contents in output.txt.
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

static int word_char(int c)
{
    return isalnum(c) || c == '_';
}

static int valid_word(const char *s)
{
    if (!*s) return 0;
    while (*s) if (!word_char((unsigned char)*s++)) return 0;
    return 1;
}

int main(void)
{
    char from[100], to[100];
    if (!input("Word to find: ", from, sizeof from) || !valid_word(from) ||
        !input("Replacement word: ", to, sizeof to) || !valid_word(to))
        return bad_input();

    FILE *in = open_file("input.txt", "r");
    if (!in) return EXIT_FAILURE;
    FILE *out = open_file("output.txt", "w");
    if (!out) return done(in, 0);

    size_t target = strlen(from), length = 0, replaced = 0;
    char word[100];
    int c, ok = 1, long_word = 0;
    do {
        c = fgetc(in);
        if (c != EOF && word_char(c)) {
            if (long_word) ok = fputc(c, out) != EOF;
            else if (length < target) word[length++] = (char)c;
            else {
                ok = fwrite(word, 1, length, out) == length && fputc(c, out) != EOF;
                long_word = 1;
            }
        } else {
            if (length && !long_word) {
                if (length == target && memcmp(word, from, length) == 0) {
                    ok = fputs(to, out) != EOF;
                    if (ok) replaced++;
                } else ok = fwrite(word, 1, length, out) == length;
            }
            if (ok && c != EOF) ok = fputc(c, out) != EOF;
            length = 0;
            long_word = 0;
        }
    } while (ok && c != EOF);

    if (ferror(in)) ok = 0;
    if (!close_file(in)) ok = 0;
    int status = done(out, ok);
    if (status == EXIT_SUCCESS) printf("Replaced %zu occurrence(s). Saved output.txt.\n", replaced);
    return status;
}
