#ifndef _GPOINT_PORTABLE_H_
#define _GPOINT_PORTABLE_H_

#include <stdlib.h>
#include <stdarg.h>
#include <stdio.h>

/**
 * Copies the string at `src` to `dest`, max `dest_size - 1` characters.
 * NUL-terminates `dest` as long as `dest_size` is not zero.
 * 
 * \param dest A pointer to the destination buffer
 * \param src A pointer to the string to copy
 * \param dest_size The size of data to copy
 * \return The length of `src`
 */
size_t portable_strlcpy(char *dest, const char *src, size_t dest_size);

/**
 * Concatenates `src` to `dest` so that `dest` contains max `dest_size - 1`
 * characters. NUL-terminates `dest` as long as the size of `dest` is less
 * than `dest_size`.
 * 
 * \param dest A pointer to the destination buffer containing the string to
 * concatenate to
 * \param src The string to concatenate
 * \param dest_size The max size of `dest` after concatenation, including NUL
 * \return The length of `dest` after concatenation
 */
size_t portable_strlcat(char *dest, const char *src, size_t dest_size);

/**
 * Attempts to print the format specified by `format` and `ap` to a dynamically
 * allocated buffer, which is assigned to the value pointed to by `ret`.
 * NUL-terminates the formatted string. The memory pointed to by `ret` must be
 * freed by the caller.
 * 
 * \param ret A reference to a variable to be assigned as the pointer to the
 * formatted string
 * \param format The format
 * \param ap The parameter list
 * \return The length of the final string, or a negative value on error
 */
int portable_vasprintf(char **ret, const char *format, va_list ap);

/**
 * Attempts to print the format specified by `format` to a dynamically
 * allocated buffer, which is assigned to the value pointed to by `ret`.
 * NUL-terminates the formatted string. The memory pointed to by `ret` must be
 * freed by the caller.
 * \param ret A reference to a variable to be assigned as the pointer to the
 * formatted string
 * \param format The format
 * \return The length of the final string, or a negative value on error
 */
int portable_asprintf(char **ret, const char *format, ...);

/**
 * Gets a line from `stream`, or if no newline is found, the rest of `stream`
 * and writes it to the buffer pointed to by `lineptr`. The buffer will be
 * NUL-terminated. If `*lineptr` is NULL or not large enough, as specified
 * by `*n`, a new buffer is allocated using `realloc`. The caller is
 * responsible for freeing *lineptr if it was allocated. The newline will be
 * included in the written line.
 * 
 * \param lineptr A reference to a buffer of size `*n`, or a reference to
 * NULL to allocate a new buffer
 * \param n A pointer to the size of `*lineptr` when calling. Will be se to
 * the size of `*lineptr` if a new buffer is allocated
 * \param stream A stream of characters to read from
 * \return The number of characters written, not including NUL, or `-1` on
 * error or EOF. `errno` will be assigned on error
 */
ssize_t portable_getline(char **lineptr, size_t *n, FILE *stream);

#endif