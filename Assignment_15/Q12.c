/*
Program 12: Demonstrate Random Access Using fseek()

Write a C program to store ten integers in a binary file. Ask the user for a
record position and display the integer at that position using fseek(),
ftell(), and rewind().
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

static int integer(const char *s, int *n)
{
    char *end;
    errno = 0;
    long value = strtol(s, &end, 10);
    if (end == s || errno || value < INT_MIN || value > INT_MAX) return 0;
    while (isspace((unsigned char)*end)) end++;
    if (*end) return 0;
    *n = (int)value;
    return 1;
}

static int ask_int(const char *prompt, int *n)
{
    char line[64];
    return input(prompt, line, sizeof line) && integer(line, n);
}

static int bad_input(void)
{
    fputs("Invalid or incomplete input.\n", stderr);
    return EXIT_FAILURE;
}

int main(void)
{
    int values[10], position;
    for (int i = 0; i < 10; i++)
        if (!ask_int("Integer: ", &values[i])) return bad_input();
    if (!ask_int("Record position (1-10): ", &position) ||
        position < 1 || position > 10) return bad_input();

    FILE *fp = open_file("integers.dat", "w+b");
    if (!fp) return EXIT_FAILURE;
    if (fwrite(values, sizeof values[0], 10, fp) != 10 || fflush(fp) != 0)
        return done(fp, 0);
    rewind(fp);
    if (ftell(fp) != 0) return done(fp, 0);
    long offset = (long)(position - 1) * (long)sizeof values[0];
    if (fseek(fp, offset, SEEK_SET) != 0) return done(fp, 0);
    long actual = ftell(fp);
    int result;
    if (actual < 0 || fread(&result, sizeof result, 1, fp) != 1) return done(fp, 0);
    int status = done(fp, 1);
    if (status == EXIT_SUCCESS)
        printf("Record %d (byte offset %ld): %d\n", position, actual, result);
    return status;
}
