#include "file_store.h"

#include <errno.h>
#include <fcntl.h>
#include <inttypes.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <unistd.h>

FILE *file_open_regular(const char *path, off_t *size)
{
    /* Open before checking the type so the check applies to the actual input. */
    int fd = open(path, O_RDONLY | O_NONBLOCK | O_CLOEXEC);
    if (fd < 0)
        return NULL;
    struct stat info;
    if (fstat(fd, &info) == 0) {
        if (S_ISREG(info.st_mode)) {
            FILE *file = fdopen(fd, "rb");
            if (file) {
                if (size)
                    *size = info.st_size;
                return file;
            }
        } else {
            errno = EINVAL;
        }
    }
    int error = errno;
    close(fd);
    errno = error;
    return NULL;
}

void *file_read_regular(const char *path, size_t *size)
{
    off_t length;
    FILE *file = file_open_regular(path, &length);
    if (!file)
        return NULL;

    int error = 0;
    void *bytes = NULL;
    if (length < 0 || (uintmax_t)length > SIZE_MAX) {
        error = EFBIG;
    } else {
        size_t count = (size_t)length;
        bytes = malloc(count ? count : 1);
        if (!bytes)
            error = errno;
        else if (fread(bytes, 1, count, file) != count || fgetc(file) != EOF || ferror(file))
            error = EIO;
    }
    if (fclose(file) != 0 && !error)
        error = errno;
    if (error) {
        free(bytes);
        errno = error;
        return NULL;
    }

    *size = (size_t)length;
    return bytes;
}

static int lock_file_at(int directory, const char *path)
{
    int fd = openat(directory, path, O_CREAT | O_RDWR | O_NONBLOCK | O_NOFOLLOW | O_CLOEXEC, 0600);
    if (fd < 0)
        return -1;
    struct stat info;
    int error;
    if (fstat(fd, &info) != 0)
        error = errno;
    else if (!S_ISREG(info.st_mode))
        error = EINVAL;
    else if (flock(fd, LOCK_EX | LOCK_NB) == 0)
        return fd;
    else
        error = errno;
    close(fd);
    errno = error;
    return -1;
}

int file_lock_exclusive(const char *path)
{
    return lock_file_at(AT_FDCWD, path);
}

static const char *file_name(const char *path)
{
    const char *separator = strrchr(path, '/');
    return separator ? separator + 1 : path;
}

static int open_parent(const char *path, const char *name)
{
    size_t parent_length = (size_t)(name - path);
    char parent_path[PATH_MAX] = ".";
    if (parent_length >= sizeof parent_path) {
        errno = ENAMETOOLONG;
        return -1;
    }
    if (parent_length) {
        memcpy(parent_path, path, parent_length);
        parent_path[parent_length] = '\0';
    }
#ifdef O_SEARCH
    return open(parent_path, O_SEARCH | O_CLOEXEC);
#else
    return open(parent_path, O_RDONLY | O_DIRECTORY | O_CLOEXEC);
#endif
}

int file_store_lock(const char *path)
{
    const char lock_directory[] = ".ffta2-locks";
    const char *name = file_name(path);
    if (!*name) {
        errno = EINVAL;
        return -1;
    }
    /* Keep a stable lock inode while file_store replaces the cartridge and sidecar. */
    int parent = open_parent(path, name);
    if (parent < 0)
        return -1;
    int directory = -1;
    if (mkdirat(parent, lock_directory, 0700) == 0 || errno == EEXIST)
        directory = openat(parent, lock_directory, O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC);
    int fd = directory < 0 ? -1 : lock_file_at(directory, name);
    int error = errno;
    if (directory >= 0)
        close(directory);
    close(parent);
    if (fd < 0)
        errno = error;
    return fd;
}

static int check_destination(int directory, const char *name)
{
    struct stat destination;
    if (fstatat(directory, name, &destination, AT_SYMLINK_NOFOLLOW) != 0)
        return errno == ENOENT ? 0 : -1;
    if (S_ISREG(destination.st_mode) || S_ISLNK(destination.st_mode))
        return 0;
    errno = S_ISDIR(destination.st_mode) ? EISDIR : EINVAL;
    return -1;
}

static int open_staged_file(int directory, const char *name, char *staged, size_t capacity)
{
    for (int attempt = 0; attempt < 32; attempt++) {
        uint64_t suffix;
        arc4random_buf(&suffix, sizeof suffix);
        snprintf(staged, capacity, ".ffta2-%016" PRIx64, suffix);
        if (!strcasecmp(staged, name))
            continue;
        int fd = openat(directory, staged, O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC, 0600);
        if (fd >= 0 || errno != EEXIST)
            return fd;
    }
    errno = EEXIST;
    return -1;
}

int file_store_begin(FileStore *store, const char *path)
{
    size_t path_length = strlen(path);
    if (!path_length) {
        errno = ENOENT;
        return -1;
    }
    if (path_length >= sizeof store->path) {
        errno = ENAMETOOLONG;
        return -1;
    }
    const char *name = file_name(path);
    if (!*name) {
        struct stat destination;
        if (lstat(path, &destination) == 0)
            errno = EISDIR;
        return -1;
    }
    /* Keep staging, publication and cleanup relative to the same directory. */
    int directory = open_parent(path, name);
    if (directory < 0)
        return -1;
    int fd = check_destination(directory, name) == 0
        ? open_staged_file(directory, name, store->staged, sizeof store->staged) : -1;
    FILE *stream = fd >= 0 ? fdopen(fd, "wb") : NULL;
    if (!stream) {
        int error = errno;
        if (fd >= 0) {
            close(fd);
            unlinkat(directory, store->staged, 0);
        }
        close(directory);
        errno = error;
        return -1;
    }
    memmove(store->path, path, path_length + 1);
    store->directory = directory;
    store->stream = stream;
    return 0;
}

void file_store_discard(FileStore *store)
{
    if (!store->stream)
        return;
    fclose(store->stream);
    store->stream = NULL;
    unlinkat(store->directory, store->staged, 0);
    close(store->directory);
}

int file_store_commit(FileStore *store)
{
    FILE *stream = store->stream;
    int error = 0;
    if (ferror(stream))
        error = EIO;
    else if (fflush(stream) != 0 || fsync(fileno(stream)) != 0)
        error = errno ? errno : EIO;
    if (fclose(stream) != 0 && !error)
        error = errno;
    store->stream = NULL;
    const char *name = file_name(store->path);
    int directory = store->directory;
    if (!error) {
        if (check_destination(directory, name) != 0 || renameat(directory, store->staged, directory, name) != 0)
            error = errno;
    }
    if (error)
        unlinkat(directory, store->staged, 0);
    close(directory);
    if (!error)
        return 0;
    errno = error;
    return -1;
}

int file_store(const char *path, const void *data, size_t size)
{
    FileStore store = {0};
    if (file_store_begin(&store, path) != 0)
        return -1;
    if (fwrite(data, 1, size, store.stream) != size) {
        int error = errno ? errno : EIO;
        file_store_discard(&store);
        errno = error;
        return -1;
    }
    return file_store_commit(&store);
}
