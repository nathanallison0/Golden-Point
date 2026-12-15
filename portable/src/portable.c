#include <portable.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <errno.h>

size_t portable_strlcpy(char *dest, const char *src, size_t dest_size) {
    size_t src_len = strlen(src);

    if (dest_size != 0) {
        if (src_len > dest_size - 1) {
            memcpy(dest, src, dest_size - 1);
            dest[dest_size - 1] = '\0';
        } else {
            memcpy(dest, src, src_len + 1);
        }
    }

    return src_len;
}

size_t portable_strlcat(char *dest, const char *src, size_t dest_size) {
    char *dest_terminator = strchr(dest, '\0');
    size_t initial_len = dest_terminator - dest;
    return initial_len + portable_strlcpy(dest_terminator, src, dest_size - initial_len);
}

int portable_vasprintf(char **ret, const char *format, va_list ap) {
    // Initialize at null in case of later error
    *ret = NULL;

    // Copy args because vsnprintf might consume them
    va_list args;
    va_copy(args, ap);

    // Get the would-be length of the formatted string
    int length = vsnprintf(NULL, 0, format, args);
    va_end(args);

    if (length < 0) {
        return -1;
    }

    // Allocate size for terminating character
    char *buffer = malloc(length + 1);

    // Make another copy for formatting
    va_copy(args, ap);

    int result = vsnprintf(buffer, length + 1, format, args);
    va_end(args);

    if (result < 0) {
        free(buffer);
        return result;
    }

    *ret = buffer;

    return result;
}

int portable_asprintf(char **ret, const char *format, ...) {
    va_list args;
    va_start(args, format);
    int result = portable_vasprintf(ret, format, args);
    va_end(args);
    return result;
}

#define MIN_BUFFER_SIZE 128

ssize_t portable_getline(char **lineptr, size_t *n, FILE *stream) {
    if (lineptr == NULL || stream == NULL || n == NULL) {
        errno = EINVAL;
        return -1;
    }

    int c = getc(stream);
    if (c == EOF) {
        return -1;
    }

    if (*lineptr == NULL) {
        *lineptr = malloc(MIN_BUFFER_SIZE);
        if (*lineptr == NULL) {
            errno = ENOMEM;
            return -1;
        }
        *n = MIN_BUFFER_SIZE;
    }

    size_t pos = 0;
    while (c != EOF) {
        if (pos + 1 >= *n) {
            size_t new_size = *n + (*n >> 2);
            if (new_size < MIN_BUFFER_SIZE) {
                new_size = MIN_BUFFER_SIZE;
            }

            // If the unsigned length wraps around, error on excessive memory
            if (new_size <= *n) {
                errno = ENOMEM;
                return -1;
            }

            char *new_ptr = realloc(*lineptr, new_size);
            if (new_ptr == NULL) {
                errno = ENOMEM;
                return -1;
            }

            *n = new_size;
            *lineptr = new_ptr;
        }

        ((unsigned char *) (*lineptr))[pos++] = c;
        if (c == '\n') {
            break;
        }
        c = getc(stream);
    }

    (*lineptr)[pos] = '\0';

    // Check for IO error
    if (c == EOF && !feof(stream)) {
        return -1;
    }

    return pos;
}