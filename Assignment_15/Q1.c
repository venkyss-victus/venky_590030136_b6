/*
Program 1: Create and Write to a Text File

Write a C program to create a file named notes.txt and write the student
name, roll number, course name, and marks in three subjects into the file
using fprintf(). Read all values from the user.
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
    char name[100], course[100];
    int roll;
    double m[3];
    if (!input("Student name: ", name, sizeof name) ||
        !ask_int("Roll number: ", &roll) ||
        !input("Course name: ", course, sizeof course)) return bad_input();
    for (int i = 0; i < 3; i++)
        if (!ask_num("Subject marks: ", &m[i]) || m[i] < 0 || m[i] > 100)
            return bad_input();

    FILE *fp = open_file("notes.txt", "w");
    if (!fp) return EXIT_FAILURE;
    int ok = fprintf(fp, "Name: %s\nRoll number: %d\nCourse: %s\n"
                     "Marks: %.2f %.2f %.2f\n", name, roll, course, m[0], m[1], m[2]) >= 0;
    int status = done(fp, ok);
    if (status == EXIT_SUCCESS) puts("Saved notes.txt.");
    return status;
}
