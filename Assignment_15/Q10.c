/*
Program 10: Search a Record in a Binary File

Write a C program to search for a student by roll number in students.dat
using fread(). Display the complete record if it is found; otherwise display
an appropriate message.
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

typedef struct {
    int roll;
    char name[100];
    double marks;
} Student;

static void show(Student s)
{
    printf("Roll: %d | Name: %s | Marks: %.2f\n", s.roll, s.name, s.marks);
}

static int record(FILE *fp, void *data, size_t size)
{
    size_t n = fread(data, 1, size, fp);
    if (n == size) return 1;
    if (n == 0 && feof(fp) && !ferror(fp)) return 0;
    return -1;
}

int main(void)
{
    int roll;
    if (!ask_int("Roll number to search: ", &roll)) return bad_input();
    FILE *fp = open_file("students.dat", "rb");
    if (!fp) return EXIT_FAILURE;

    Student s;
    int read;
    while ((read = record(fp, &s, sizeof s)) == 1) {
        if (s.roll == roll) {
            show(s);
            return done(fp, 1);
        }
    }
    if (read == 0) puts("Student not found.");
    return done(fp, read == 0);
}
