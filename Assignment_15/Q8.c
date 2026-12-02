/*
Program 8: Store and Retrieve Student Records in a Binary File

Define a structure Student containing roll number, name, and marks. Store
five student records in students.dat using fwrite(), read them using
fread(), and display all records.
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

typedef struct {
    int roll;
    char name[100];
    double marks;
} Student;

static void show(Student s)
{
    printf("Roll: %d | Name: %s | Marks: %.2f\n", s.roll, s.name, s.marks);
}

int main(void)
{
    Student s[5] = {0};
    for (size_t i = 0; i < 5; i++) {
        printf("\nStudent %zu\n", i + 1);
        if (!ask_int("Roll number: ", &s[i].roll) ||
            !input("Name: ", s[i].name, sizeof s[i].name) ||
            !ask_num("Marks: ", &s[i].marks) || s[i].marks < 0 || s[i].marks > 100)
            return bad_input();
    }

    FILE *fp = open_file("students.dat", "wb");
    if (!fp) return EXIT_FAILURE;
    if (done(fp, fwrite(s, sizeof s[0], 5, fp) == 5) != EXIT_SUCCESS)
        return EXIT_FAILURE;

    fp = open_file("students.dat", "rb");
    if (!fp) return EXIT_FAILURE;
    if (fread(s, sizeof s[0], 5, fp) != 5) return done(fp, 0);
    puts("\nStudent records:");
    for (size_t i = 0; i < 5; i++) show(s[i]);
    return done(fp, 1);
}
