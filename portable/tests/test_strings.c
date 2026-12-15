#include <portable.h>
#include <stdio.h>
#include <stdarg.h>

int main() {
    char s1[22] = "First string";
    char s2[] = "Second string";

    printf("%s\n%s\n", s1, s2);

    puts("1234567890123456789012345");

    char dest[10];
    size_t src_len = portable_strlcpy(dest, s1, sizeof(dest));
    printf("%s\n", dest);

    size_t final_len = portable_strlcat(s1, s2, sizeof(s1));
    printf("%s\n", s1);

    printf("%llu\n%llu\n", src_len, final_len);

    #define I 20000
    #define F 3.14
    char *s3;
    portable_asprintf(
        &s3,
        "%s, %s, %d, %f, %p",
         s1, s2, I,  F,  s1
    );

    char *null_string = "NULL";
    if (s3 == NULL) {
        s3 = null_string;
    }

    printf("%s\n", s3);

    if (s3 != null_string) {
        free(s3);
    }

    return 0;
}