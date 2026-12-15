#include <portable.h>
#include <stdio.h>

#define FILENAME "tests/test_getline.c"

int main() {
    FILE *f = fopen(FILENAME, "r");
    if (!f) {
        fprintf(stderr, "Could not open file " FILENAME);
        return 1;
    }

    char *line = NULL;
    size_t len = 0;
    while (portable_getline(&line, &len, f) != -1) {
        printf("%s", line);
    }

    fclose(f);
}