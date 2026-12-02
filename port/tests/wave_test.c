/* Capture synthetic silence through the native audio recorder. */
#include "spu.h"

#include <assert.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

unsigned char *khdays_window;

enum { FRAME_COUNT = 300, CAPTURE_SIZE = 44 + FRAME_COUNT * SPU_CHANNELS * 2 };

static size_t read_wave(const char *path, unsigned char *bytes, size_t capacity)
{
    FILE *file = fopen(path, "rb");
    assert(file);
    size_t size = fread(bytes, 1, capacity, file);
    assert(feof(file) && !ferror(file) && !fclose(file));
    return size;
}

static uint32_t word(const unsigned char *bytes)
{
    return bytes[0] | (uint32_t)bytes[1] << 8 | (uint32_t)bytes[2] << 16 | (uint32_t)bytes[3] << 24;
}

static void check_moved_directory(const unsigned char *expected)
{
    char root[] = "/tmp/ffta2-wave-parent.XXXXXX";
    assert(mkdtemp(root));
    char original[sizeof root + sizeof "/original"], moved[sizeof root + sizeof "/moved"];
    char initial[sizeof original + sizeof "/capture.wav"], published[sizeof moved + sizeof "/capture.wav"];
    snprintf(original, sizeof original, "%s/original", root);
    snprintf(moved, sizeof moved, "%s/moved", root);
    snprintf(initial, sizeof initial, "%s/capture.wav", original);
    snprintf(published, sizeof published, "%s/capture.wav", moved);
    assert(!mkdir(original, 0700));

    spu_reset(0);
    assert(spu_open_wave(initial));
    spu_advance(FRAME_COUNT * 1024);
    assert(!rename(original, moved) && !mkdir(original, 0700));
    const char marker[] = "different directory";
    FILE *file = fopen(initial, "wb");
    assert(file && fwrite(marker, 1, sizeof marker, file) == sizeof marker && !fclose(file));
    assert(spu_finish_wave());

    unsigned char actual[CAPTURE_SIZE + 1];
    assert(read_wave(initial, actual, sizeof actual) == sizeof marker);
    assert(!memcmp(actual, marker, sizeof marker));
    assert(read_wave(published, actual, sizeof actual) == CAPTURE_SIZE);
    assert(!memcmp(actual, expected, CAPTURE_SIZE));
    assert(!unlink(initial) && !unlink(published) && !rmdir(original) && !rmdir(moved) && !rmdir(root));
}

int main(void)
{
    char directory[] = "/tmp/ffta2-wave.XXXXXX";
    assert(mkdtemp(directory));
    assert(!spu_open_wave(""));
    if (spu_open_wave(directory)) {
        assert(!rmdir(directory));
        fprintf(stderr, "WAV capture accepted a directory destination.\n");
        return 1;
    }
    char path[sizeof directory + sizeof "/previous.wav"];
    snprintf(path, sizeof path, "%s/previous.wav", directory);
    const char previous[] = "previous recording";
    FILE *file = fopen(path, "wb");
    assert(file && fwrite(previous, 1, sizeof previous, file) == sizeof previous && !fclose(file));

    spu_reset(0);
    assert(spu_open_wave(path));
    spu_advance(FRAME_COUNT * 1024);
    unsigned char expected[CAPTURE_SIZE + 1], actual[CAPTURE_SIZE + 1];
    assert(read_wave(path, actual, sizeof actual) == sizeof previous);
    assert(!memcmp(actual, previous, sizeof previous));
    assert(spu_finish_wave());
    assert(read_wave(path, expected, sizeof expected) == CAPTURE_SIZE);
    assert(!memcmp(expected, "RIFF", 4) && !memcmp(expected + 8, "WAVEfmt ", 8));
    assert(word(expected + 4) == CAPTURE_SIZE - 8 && word(expected + 24) == SPU_SAMPLE_RATE);
    assert(!memcmp(expected + 36, "data", 4) && word(expected + 40) == CAPTURE_SIZE - 44);
    for (size_t i = 44; i < CAPTURE_SIZE; i++)
        assert(expected[i] == 0);

    struct rlimit limit;
    assert(!getrlimit(RLIMIT_FSIZE, &limit));
    struct rlimit restricted = limit;
    restricted.rlim_cur = 128;
    void (*handler)(int) = signal(SIGXFSZ, SIG_IGN);
    assert(handler != SIG_ERR && !setrlimit(RLIMIT_FSIZE, &restricted));
    spu_reset(0);
    assert(spu_open_wave(path));
    spu_advance(1024 * 1024);
    assert(!spu_finish_wave());
    assert(!setrlimit(RLIMIT_FSIZE, &limit) && signal(SIGXFSZ, handler) != SIG_ERR);
    assert(read_wave(path, actual, sizeof actual) == CAPTURE_SIZE);
    assert(!memcmp(actual, expected, CAPTURE_SIZE));

    pid_t child = fork();
    assert(child >= 0);
    if (!child) {
        spu_reset(0);
        assert(spu_open_wave(path));
        spu_advance(FRAME_COUNT * 1024);
        exit(2);
    }
    int status;
    assert(waitpid(child, &status, 0) == child && WIFEXITED(status) && WEXITSTATUS(status) == 2);
    assert(read_wave(path, actual, sizeof actual) == CAPTURE_SIZE);
    assert(!memcmp(actual, expected, CAPTURE_SIZE));
    assert(!unlink(path) && !rmdir(directory));
    check_moved_directory(expected);
    puts("WAV header, partial buffer, interrupted write, and cleanup passed.");
    return 0;
}
