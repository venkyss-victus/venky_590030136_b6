/*
Program 5: Read a Text File Line by Line

Write a C program to read story.txt line by line using fgets(). Display each
line with its line number and find the longest line in the file.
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

int main(void)
{
    FILE *fp = open_file("story.txt", "r");
    if (!fp) return EXIT_FAILURE;
    char *longest = NULL, *line;
    size_t i = 0, best = 0, length = 0;
    int read;
    while ((read = get_line(fp, &line)) == 1) {
        size_t n = strlen(line);
        printf("%zu: %s\n", ++i, line);
        if (!longest || n > length) {
            free(longest);
            longest = line;
            length = n;
            best = i;
        } else free(line);
    }
    int status = done(fp, read == 0);
    if (status == EXIT_SUCCESS) {
        if (longest) printf("Longest line: %zu (%zu characters)\n%s\n", best, length, longest);
        else puts("File is empty.");
    }
    free(longest);
    return status;
}
