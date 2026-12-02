/*
Program 13: Read and Analyze a CSV Dataset

Assume students.csv has the fields ID, Name, Age, Gender, Marks, and
Attendance. Write a C program to display the number of records, average
marks, highest marks, lowest marks, average attendance, and the details of
the student with the highest marks.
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

static int get_line(FILE *fp, char **result)
{
    char chunk[256], *line = NULL;
    size_t size = 0;
    while (fgets(chunk, sizeof chunk, fp)) {
        size_t n = strlen(chunk);
        if (n > (size_t)-1 - size - 1) { free(line); return -1; }
        char *p = realloc(line, size + n + 1);
        if (!p) { free(line); return -1; }
        line = p;
        memcpy(line + size, chunk, n + 1);
        size += n;
        if (n && chunk[n-1] == '\n') break;
    }
    if (ferror(fp)) { free(line); return -1; }
    if (!line) return 0;
    if (size && line[size-1] == '\n') line[--size] = '\0';
    if (size && line[size-1] == '\r') line[--size] = '\0';
    *result = line;
    return 1;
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

typedef struct {
    int id, age, missing;
    char name[160], gender[40];
    double marks, attendance;
} Student;

static char *trim(char *s)
{
    while (isspace((unsigned char)*s)) s++;
    size_t n = strlen(s);
    while (n && isspace((unsigned char)s[n-1])) s[--n] = '\0';
    return s;
}

static int split_csv(const char *p, char *buf, char *field[6])
{
    for (int i = 0; i < 6; i++) {
        while (*p == ' ' || *p == '\t') p++;
        field[i] = buf;
        if (*p == '"') {
            p++;
            for (;;) {
                if (!*p) return 0;
                if (*p == '"') {
                    if (p[1] != '"') { p++; break; }
                    p++;
                }
                *buf++ = *p++;
            }
            while (*p == ' ' || *p == '\t') p++;
            *buf++ = '\0';
        } else {
            while (*p && *p != ',') {
                if (*p == '"') return 0;
                *buf++ = *p++;
            }
            *buf++ = '\0';
            field[i] = trim(field[i]);
        }
        if (i == 5) return *p == '\0';
        if (*p != ',') return 0;
        p++;
    }
    return 0;
}

static int equals_ignore_case(const char *a, const char *b)
{
    while (*a && *b && tolower((unsigned char)*a) == tolower((unsigned char)*b)) {
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

static int is_header(const char *line, char *buf)
{
    const char *expected[] = {"ID", "Name", "Age", "Gender", "Marks", "Attendance"};
    char *f[6];
    if (strncmp(line, "\xef\xbb\xbf", 3) == 0) line += 3;
    if (!split_csv(line, buf, f)) return 0;
    for (int i = 0; i < 6; i++)
        if (!equals_ignore_case(trim(f[i]), expected[i])) return 0;
    return 1;
}

static int parse_student(const char *line, char *buf, Student *s)
{
    char *f[6];
    if (!split_csv(line, buf, f)) return 0;
    char *name = trim(f[1]), *gender = trim(f[3]), *marks = trim(f[4]);
    if (!integer(f[0], &s->id) || s->id <= 0 ||
        !integer(f[2], &s->age) || s->age <= 0 ||
        !*name || strlen(name) >= sizeof s->name ||
        !*gender || strlen(gender) >= sizeof s->gender ||
        !number(f[5], &s->attendance) || s->attendance < 0 || s->attendance > 100)
        return 0;
    s->missing = *marks == '\0';
    s->marks = 0;
    if (!s->missing && (!number(marks, &s->marks) || s->marks < 0 || s->marks > 100))
        return 0;
    strcpy(s->name, name);
    strcpy(s->gender, gender);
    return 1;
}

static int next_row(FILE *fp, Student *s)
{
    char *line;
    int read;
    for (;;) {
        read = get_line(fp, &line);
        if (read != 1) return read;
        if (*trim(line)) break;
        free(line);
    }
    char *buf = malloc(strlen(line) + 1);
    if (!buf) { free(line); return -1; }
    int ok = parse_student(line, buf, s);
    free(buf);
    free(line);
    return ok ? 1 : 2;
}

static int read_header(FILE *fp)
{
    char *line;
    int read;
    while ((read = get_line(fp, &line)) == 1) {
        if (!*trim(line)) { free(line); continue; }
        char *buf = malloc(strlen(line) + 1);
        int ok = buf && is_header(line, buf);
        free(buf);
        free(line);
        if (ok) return 1;
        break;
    }
    fputs("Expected CSV header: ID,Name,Age,Gender,Marks,Attendance\n", stderr);
    return 0;
}

int main(void)
{
    FILE *fp = open_file("students.csv", "r");
    if (!fp) return EXIT_FAILURE;
    if (!read_header(fp)) return done(fp, 0);

    size_t records = 0, valid = 0, skipped = 0;
    double marks = 0, attendance = 0, low = 0;
    Student s, best = {0};
    int read;
    while ((read = next_row(fp, &s)) > 0) {
        records++;
        if (read == 2 || s.missing) { skipped++; continue; }
        if (!valid || s.marks > best.marks) best = s;
        if (!valid || s.marks < low) low = s.marks;
        marks += s.marks;
        attendance += s.attendance;
        valid++;
    }
    if (done(fp, read == 0) != EXIT_SUCCESS) return EXIT_FAILURE;
    printf("Number of records: %zu\nRecords analyzed: %zu\nSkipped records: %zu\n",
           records, valid, skipped);
    if (!valid) { puts("No complete valid records to analyze."); return EXIT_SUCCESS; }
    printf("Average marks: %.2f\nHighest marks: %.2f\nLowest marks: %.2f\n"
           "Average attendance: %.2f%%\n", marks / valid, best.marks, low, attendance / valid);
    printf("Highest scorer: ID %d | %s | Age %d | %s | Marks %.2f | Attendance %.2f%%\n",
           best.id, best.name, best.age, best.gender, best.marks, best.attendance);
    return EXIT_SUCCESS;
}
