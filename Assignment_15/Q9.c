/*
Program 9: Append Records to a Binary File

Define an Employee structure containing employee ID, name, department, and
salary. Write a C program to append new employee records to employees.dat
and display all records.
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
    int id;
    char name[100];
    char department[100];
    double salary;
} Employee;

static int record(FILE *fp, void *data, size_t size)
{
    size_t n = fread(data, 1, size, fp);
    if (n == size) return 1;
    if (n == 0 && feof(fp) && !ferror(fp)) return 0;
    return -1;
}

int main(void)
{
    int n;
    if (!ask_int("How many employees? ", &n) || n < 1) return bad_input();
    FILE *fp = open_file("employees.dat", "a+b");
    if (!fp) return EXIT_FAILURE;
    if (fseek(fp, 0, SEEK_END) != 0) return done(fp, 0);
    long size = ftell(fp);
    if (size < 0 || size % (long)sizeof(Employee) != 0) return done(fp, 0);
    for (int i = 0; i < n; i++) {
        Employee e = {0};
        if (!ask_int("Employee ID: ", &e.id) ||
            !input("Name: ", e.name, sizeof e.name) ||
            !input("Department: ", e.department, sizeof e.department) ||
            !ask_num("Salary: ", &e.salary) || e.salary < 0) {
            done(fp, 1);
            return bad_input();
        }
        if (fwrite(&e, sizeof e, 1, fp) != 1) return done(fp, 0);
    }
    if (fseek(fp, 0, SEEK_SET) != 0) return done(fp, 0);
    puts("\nEmployee records:");
    Employee e;
    int read;
    while ((read = record(fp, &e, sizeof e)) == 1)
        printf("ID: %d | Name: %.100s | Department: %.100s | Salary: %.2f\n",
               e.id, e.name, e.department, e.salary);
    return done(fp, read == 0);
}
