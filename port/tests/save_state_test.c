#include <assert.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

#include "file_store.h"
#include "save_state.h"

static unsigned char first[SAVE_STATE_DIGEST_SIZE] = {1};
static unsigned char second[SAVE_STATE_DIGEST_SIZE] = {2};
static unsigned char suspend[SAVE_STATE_DIGEST_SIZE] = {3};
static unsigned char rewritten[SAVE_STATE_DIGEST_SIZE] = {4};
static unsigned char unrelated[SAVE_STATE_DIGEST_SIZE] = {5};

static void expect(const char *text)
{
    char actual[32];
    assert(save_state_get("test.v1", actual, sizeof actual) == strlen(text) + 1);
    assert(!strcmp(actual, text));
}

static void exercise_relative_staging(void)
{
    char directory[] = "/tmp/ffta2-relative-store.XXXXXX";
    assert(mkdtemp(directory));
    int previous = open(".", O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    assert(previous >= 0 && !chdir(directory));
    assert(!chmod(directory, 0300));

    FileStore published = {0}, discarded = {0}, blocked = {0};
    assert(!file_store_begin(&published, "save") && fputs("committed", published.stream) >= 0);
    assert(!file_store_begin(&discarded, "pending") && fputs("discarded", discarded.stream) >= 0);
    assert(!file_store_begin(&blocked, "blocked") && !mkfifo("blocked", 0600));
    assert(!fchdir(previous) && !close(previous));
    assert(!file_store_commit(&published));
    file_store_discard(&discarded);
    assert(file_store_commit(&blocked) == -1 && errno == EINVAL);
    assert(!chmod(directory, 0700));

    char path[sizeof directory + sizeof "/pending"];
    snprintf(path, sizeof path, "%s/save", directory);
    size_t size;
    char *bytes = file_read_regular(path, &size);
    assert(bytes && size == strlen("committed") && !memcmp(bytes, "committed", size));
    free(bytes);
    assert(!unlink(path));
    snprintf(path, sizeof path, "%s/blocked", directory);
    struct stat original;
    assert(!lstat(path, &original) && S_ISFIFO(original.st_mode));
    assert(!unlink(path) && !rmdir(directory));
}

static void exercise_lock(const char *name)
{
    char directory[] = "/tmp/ffta2-save-lock.XXXXXX";
    assert(mkdtemp(directory));
    char save[PATH_MAX], alias[PATH_MAX], other[PATH_MAX];
    snprintf(save, sizeof save, "%s/%s", directory, name);
    snprintf(alias, sizeof alias, "%s/./%s", directory, name);
    snprintf(other, sizeof other, "%s/other.sav", directory);

    int fd = file_store_lock(save);
    assert(fd >= 0);
    int flags = fcntl(fd, F_GETFD);
    assert(flags >= 0 && (flags & FD_CLOEXEC));
    assert(access(save, F_OK) == -1 && errno == ENOENT);
    assert(!file_store(save, "old", sizeof "old"));
    assert(!file_store(save, "new", sizeof "new"));
    pid_t child = fork();
    assert(child >= 0);
    if (child == 0) {
        assert(!close(fd));
        assert(file_store_lock(alias) == -1 && errno == EWOULDBLOCK);
        int different = file_store_lock(other);
        assert(different >= 0 && !close(different));
        _exit(0);
    }
    int status;
    assert(waitpid(child, &status, 0) == child && WIFEXITED(status) && WEXITSTATUS(status) == 0);
    assert(!close(fd));
    fd = file_store_lock(alias);
    assert(fd >= 0 && !close(fd));

    char path[PATH_MAX];
    snprintf(path, sizeof path, "%s/.ffta2-locks/%s", directory, name);
    assert(!unlink(path));
    snprintf(path, sizeof path, "%s/.ffta2-locks/other.sav", directory);
    assert(!unlink(path));
    snprintf(path, sizeof path, "%s/.ffta2-locks", directory);
    assert(!rmdir(path) && !unlink(save) && !rmdir(directory));
}

static void exercise_sidecar(const char *name)
{
    char directory[] = "/tmp/ffta2-save-state.XXXXXX";
    assert(mkdtemp(directory));
    char save[sizeof directory + NAME_MAX + 1], state[sizeof save];
    snprintf(save, sizeof save, "%s/%s", directory, name);
    snprintf(state, sizeof state, "%s/%s.state", directory, name);
    char previous[sizeof directory + sizeof "/previous.state"];
    snprintf(previous, sizeof previous, "%s/previous.state", directory);

    /* The sidecar must leave the raw cartridge file byte-for-byte intact. */
    static unsigned char cartridge[65536], result[65536];
    memset(cartridge, 0xa5, sizeof cartridge);
    FILE *file = fopen(save, "wb");
    assert(file && fwrite(cartridge, 1, sizeof cartridge, file) == sizeof cartridge);
    assert(!fclose(file));

    assert(!save_state_open(save));
    save_state_load(0, first);
    assert(!save_state_get("test.v1", NULL, 0));
    assert(!save_state_publish(0, NULL, first, 1));
    assert(access(state, F_OK) == -1);

    assert(!save_state_set("test.v1", "first", sizeof "first"));
    assert(!save_state_set("unknown-mechanic.v2", "keep", sizeof "keep"));
    assert(!save_state_publish(0, NULL, first, 1));
    assert(!save_state_set("test.v1", "second", sizeof "second"));
    assert(!save_state_publish(1, NULL, second, 1));
    assert(!save_state_set("test.v1", "suspend", sizeof "suspend"));
    assert(!save_state_publish(2, NULL, suspend, 1));

    assert(!save_state_open(save));
    save_state_load(2, suspend);
    expect("suspend");
    save_state_load(1, second);
    expect("second");
    assert(!rename(state, previous) && !mkdir(state, 0700));
    assert(save_state_publish(0, first, rewritten, 0) == -1 && errno == EISDIR);
    expect("second");
    save_state_load(0, rewritten);
    expect("first");
    save_state_load(1, second);
    assert(!rmdir(state) && !rename(previous, state));
    assert(!save_state_publish(0, first, rewritten, 0));
    /* Retrying the same transition remains safe after a successful write. */
    assert(!save_state_publish(0, first, rewritten, 0));
    expect("second"); /* A stock metadata rewrite must not snapshot the active slot. */
    assert(!save_state_open(save));
    save_state_load(0, rewritten);
    expect("first");
    char small[4] = "ok";
    assert(save_state_get("test.v1", small, sizeof small) == sizeof "first");
    assert(!strcmp(small, "ok"));
    assert(save_state_get("unknown-mechanic.v2", NULL, 0) == sizeof "keep");

    save_state_load(0, unrelated);
    assert(!save_state_get("test.v1", NULL, 0));
    save_state_load(0, rewritten);
    expect("first");
    save_state_reset();
    assert(!save_state_get("test.v1", NULL, 0));
    save_state_load(0, rewritten);
    expect("first");
    assert(!save_state_set("test.v1", NULL, 0));
    assert(!save_state_publish(0, rewritten, unrelated, 1));

    assert(!save_state_open(save));
    save_state_load(0, unrelated);
    assert(!save_state_get("test.v1", NULL, 0));
    assert(save_state_get("unknown-mechanic.v2", NULL, 0) == sizeof "keep");
    file = fopen(save, "rb");
    assert(file && fread(result, 1, sizeof result, file) == sizeof result);
    assert(fgetc(file) == EOF && !fclose(file));
    assert(!memcmp(result, cartridge, sizeof result));

    /* A failed replacement keeps the previous file and can be retried. */
    assert(!rename(state, previous) && !mkdir(state, 0700));
    assert(!save_state_set("test.v1", "retried", sizeof "retried"));
    assert(save_state_publish(0, unrelated, rewritten, 1) == -1);
    assert(!rmdir(state) && !rename(previous, state));
    assert(!save_state_publish(0, unrelated, rewritten, 1));
    assert(!save_state_open(save));
    save_state_load(0, rewritten);
    expect("retried");
    save_state_load(1, second);
    expect("second");
    /* A different source digest must still clear unassociated records. */
    assert(!save_state_publish(0, rewritten, first, 0));
    assert(!save_state_publish(0, unrelated, first, 0));
    save_state_load(0, first);
    assert(!save_state_get("test.v1", NULL, 0));

    /* Unknown formats must survive future stock saves. */
    const char invalid[] = "unsupported save state";
    file = fopen(state, "wb");
    assert(file && fwrite(invalid, 1, sizeof invalid, file) == sizeof invalid);
    assert(!fclose(file));
    assert(save_state_open(save) == -1);
    save_state_load(1, second);
    assert(!save_state_get("test.v1", NULL, 0));
    assert(!save_state_set("test.v1", "new", sizeof "new"));
    assert(save_state_publish(1, second, rewritten, 1) == -1);
    file = fopen(state, "rb");
    char bytes[sizeof invalid];
    assert(file && fread(bytes, 1, sizeof bytes, file) == sizeof bytes);
    assert(fgetc(file) == EOF && !fclose(file));
    assert(!memcmp(bytes, invalid, sizeof invalid));

    assert(!unlink(state) && !unlink(save) && !rmdir(directory));
}

int main(void)
{
    char name[NAME_MAX - sizeof ".state" + 2];
    memset(name, 'a', sizeof name - 1);
    name[sizeof name - 1] = '\0';
    exercise_relative_staging();
    exercise_lock(name);
    exercise_sidecar("old.sav");
    exercise_sidecar(name); /* The final sidecar name fills NAME_MAX bytes. */
    puts("Save sidecar storage and cartridge compatibility: OK");
}
