/*
Program 4: Append Data to a Text File

Write a C program to append student records to an existing file
students.txt. Each record should contain roll number, name, and marks.
Display the complete contents after appending.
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

static int number(const char *s, double *n)
{
    char *end;
    errno = 0;
    double value = strtod(s, &end);
    if (end == s || errno || !isfinite(value)) return 0;
    while (isspace((unsigned char)*end)) end++;
    if (*end) return 0;
    *n = value;
    return 1;
}

static int ask_num(const char *prompt, double *n)
{
    char line[96];
    return input(prompt, line, sizeof line) && number(line, n);
}

static int bad_input(void)
{
    fputs("Invalid or incomplete input.\n", stderr);
    return EXIT_FAILURE;
}

int main(void)
{
    int n;
    if (!ask_int("How many students? ", &n) || n < 1) return bad_input();
    FILE *fp = open_file("students.txt", "a+");
    if (!fp) return EXIT_FAILURE;
    int c, last = '\n', ok = 1;
    if (fseek(fp, 0, SEEK_SET) != 0) return done(fp, 0);
    while ((c = fgetc(fp)) != EOF) last = c;
    if (ferror(fp)) return done(fp, 0);
    for (int i = 0; i < n; i++) {
        int roll;
        char name[100];
        double marks;
        if (!ask_int("Roll number: ", &roll) ||
            !input("Name: ", name, sizeof name) ||
            !ask_num("Marks: ", &marks) || marks < 0 || marks > 100) {
            done(fp, 1);
            return bad_input();
        }
        if (i == 0 && last != '\n' && fputc('\n', fp) == EOF) return done(fp, 0);
        if (fprintf(fp, "%d | %s | %.2f\n", roll, name, marks) < 0)
            return done(fp, 0);
    }
    if (fseek(fp, 0, SEEK_SET) != 0) return done(fp, 0);
    puts("\nAll student records:");
    while ((c = fgetc(fp)) != EOF)
        if (putchar(c) == EOF) { ok = 0; break; }
    return done(fp, ok && !ferror(fp));
}
