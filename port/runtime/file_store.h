#ifndef PORT_FILE_STORE_H
#define PORT_FILE_STORE_H

#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <sys/types.h>

/* Open a regular input file for reading and optionally return its size.
 * Reject pipes without waiting for a writer. Returns NULL and sets errno on failure. */
FILE *file_open_regular(const char *path, off_t *size);

/* Read a regular file into an allocated buffer and set its size.
 * The caller frees the buffer. Returns NULL and sets errno on failure. */
void *file_read_regular(const char *path, size_t *size);

/* Acquire an exclusive, nonblocking lock using this regular lock file.
 * Close the returned descriptor to release it. Returns -1 and sets errno on failure. */
int file_lock_exclusive(const char *path);

/* Acquire an exclusive, nonblocking session lock for path. Close the
 * returned descriptor to release it. Returns -1 and sets errno on failure. */
int file_store_lock(const char *path);

typedef struct {
    FILE *stream;
    int directory;
    char path[PATH_MAX];
    char staged[sizeof ".ffta2-0000000000000000"];
} FileStore;

/* Stage beside the destination. Commit closes the stream and replaces the file
 * in the directory opened at begin. */
int file_store_begin(FileStore *store, const char *path);
int file_store_commit(FileStore *store);
void file_store_discard(FileStore *store);

/* Replace a file atomically. Returns -1 and preserves errno on failure. */
int file_store(const char *path, const void *data, size_t size);

#endif
