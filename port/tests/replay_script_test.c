/* Run the native replay reader with synthetic RGB pixels and input sinks. */
#define main native_main
#include "../runtime/main.c"
#undef main

#include <assert.h>
#include <sys/resource.h>
#include <sys/stat.h>

unsigned char *khdays_window;
unsigned char io_regs[IO_SIZE];
static unsigned int keys, xy, vblank, player_status;
static int touch_down, touch_x, touch_y;
static unsigned char written[3];
static unsigned int counter_memory[GAME_FRAME_COUNTER / sizeof(unsigned int) + 1];
static unsigned int register_writes;
static enum { NO_NESTED_REPLAY, NESTED_FRAME, NESTED_COUNTER } nested_replay;

void io_set_keys(unsigned int mask) { keys = mask; }
void arm7_set_xy(unsigned int mask) { xy = mask; }
void arm7_set_touch(int touched, int x, int y)
{
    touch_down = touched;
    touch_x = x;
    touch_y = y;
}
void arm7_set_vblank(unsigned int count, int frozen)
{
    assert(!frozen);
    vblank = count;
}
void arm7_set_player_status(unsigned int status) { player_status = status; }
int ui_input_event(const UiEvent *event) { (void)event; return 0; } /* "pointer" lines (--screens wide) */
void khdays_io_store(khdays_ref address, unsigned int size, unsigned int value)
{
    assert(size == 1 && address >= 0x04000000 && address < 0x04000000 + sizeof written);
    register_writes++;
    if (nested_replay == NESTED_FRAME) {
        nested_replay = NO_NESTED_REPLAY;
        script_step(3);
    } else if (nested_replay == NESTED_COUNTER) {
        nested_replay = NO_NESTED_REPLAY;
        W32(GAME_FRAME_COUNTER) = 3;
        script_poll();
    }
    written[address - 0x04000000] = (unsigned char)value;
    IO8(address - 0x04000000) = (unsigned char)value;
}
int window_range_accessible(khdays_ref address, size_t size, int writable)
{
    return address == 0x02000400 && size == sizeof written && !writable;
}
void *window_host(khdays_ref address, size_t size)
{
    assert(address == 0x02000400 && size == sizeof written);
    return written;
}
void gpu2d_screens_rgb(unsigned char *out) { memset(out, 0, GPU_W * GPU_H * 2 * 3); }
int display_verify_picture(const unsigned char *rgb) { (void)rgb; return -1; }
unsigned long long events_frame(void) { return 12; }
void os_dump_threads(void) { fprintf(stderr, "fixture threads\n"); }

static bool check_png(const char *path)
{
    FILE *file = fopen(path, "rb");
    if (!file)
        return false;
    static const unsigned char iend[] = {0, 0, 0, 0, 'I', 'E', 'N', 'D', 0xae, 0x42, 0x60, 0x82};
    char signature[8], end[sizeof iend];
    bool valid = fread(signature, 1, sizeof signature, file) == sizeof signature &&
        !memcmp(signature, "\x89PNG\r\n\x1a\n", sizeof signature) &&
        !fseek(file, -(long)sizeof end, SEEK_END) &&
        fread(end, 1, sizeof end, file) == sizeof end && !memcmp(end, iend, sizeof end);
    assert(!fclose(file));
    return valid;
}

static bool failed_capture_preserves(const char *path)
{
    const unsigned char original[] = {0x12, 0x34, 0x56};
    const unsigned char replacement[] = {0xab, 0xcd, 0xef};
    assert(!write_png(path, original, 1, 1));
    unsigned char before[128], after[128];
    FILE *file = fopen(path, "rb");
    assert(file);
    size_t size = fread(before, 1, sizeof before, file);
    assert(size > 32 && feof(file) && !fclose(file));

    struct rlimit limit;
    assert(!getrlimit(RLIMIT_FSIZE, &limit));
    struct rlimit restricted = limit;
    restricted.rlim_cur = 32;
    void (*handler)(int) = signal(SIGXFSZ, SIG_IGN);
    assert(handler != SIG_ERR);
    assert(!setrlimit(RLIMIT_FSIZE, &restricted));
    int status = write_png(path, replacement, 1, 1);
    assert(!setrlimit(RLIMIT_FSIZE, &limit));
    assert(signal(SIGXFSZ, handler) != SIG_ERR);
    assert(status == -1);

    file = fopen(path, "rb");
    assert(file);
    size_t actual = fread(after, 1, sizeof after, file);
    assert(feof(file) && !fclose(file));
    assert(!unlink(path));
    return actual == size && !memcmp(after, before, size);
}

static void check_capture_arguments(void)
{
    unsigned long long value;
    const char *end = parse_number("0x14", 0, &value);
    assert(end && !*end && value == 20);
    assert(!parse_number(" -1", 0, &value));
    assert(!parse_number("18446744073709551616", 0, &value));

    Shot shot;
    char argument[600];
    memcpy(argument, "0x2:", 4);
    memset(argument + 4, 'a', sizeof argument - 5);
    argument[20] = ' ';
    argument[sizeof argument - 1] = '\0';
    assert(parse_shot(&shot, argument) == 0 && shot.frame == 2 && shot.path == argument + 4);
    assert(parse_shot(&shot, "-1:frame.png") == -1);
    assert(parse_shot(&shot, "18446744073709551616:frame.png") == -1);
    assert(parse_shot(&shot, "2:") == -1);

    Dump request;
    assert(parse_dump(&request, "02000400:0x3@0x2") == 0);
    assert(request.addr == 0x02000400 && request.len == 3 && request.frame == 2 && !request.at_end);
    assert(parse_dump(&request, "02000400:3") == 0 && request.at_end);
    assert(parse_dump(&request, "ffffffff:1@18446744073709551615") == 0);
    assert(request.addr == UINT_MAX && request.frame == ULLONG_MAX && !request.at_end);
    const char *bad[] = {
        "02000400", "02000400,3", "02000400:", "02000400:-1", "02000400:3@",
        "02000400:3@2junk", "ffffffff:2", "100000000:1", "02000400:4294967296",
    };
    for (size_t i = 0; i < sizeof bad / sizeof bad[0]; i++)
        assert(parse_dump(&request, bad[i]) == -1);
}

static void check_replay_input(const char *directory)
{
    char path[PATH_MAX], alias[PATH_MAX];
    snprintf(path, sizeof path, "%s/input.script", directory);
    snprintf(alias, sizeof alias, "%s/alias.script", directory);
    const char row[] = "2 keys 1\n";
    FILE *file = fopen(path, "w");
    assert(file && fputs(row, file) >= 0 && !fclose(file));
    assert(!symlink(path, alias));

    off_t size;
    file = file_open_regular(alias, &size);
    assert(file && size == (off_t)(sizeof row - 1));
    char buffer[sizeof row];
    assert(fgets(buffer, sizeof buffer, file) && !strcmp(buffer, row) && !fclose(file));
    assert(!unlink(path) && !mkfifo(path, 0600));
    alarm(3);
    assert(!file_open_regular(alias, NULL) && errno == EINVAL);
    alarm(0);
    assert(!file_open_regular(directory, NULL) && errno == EINVAL);
    assert(!unlink(path) && !unlink(alias));
}

static bool check_nested_replay(int by_game_counter)
{
    script = tmpfile();
    assert(script);
    assert(fputs("2 write 04000000 010203\n2 write 04000000 040506\n3 keys 27\n5 keys 28\n", script) >= 0);
    rewind(script);
    register_writes = 0;
    keys = 0;
    by_counter = by_game_counter;
    khdays_window = (unsigned char *)counter_memory;
    W32(GAME_FRAME_COUNTER) = 2;
    if (by_counter) {
        nested_replay = NESTED_COUNTER;
        script_poll();
    } else {
        nested_replay = NESTED_FRAME;
        script_step(2);
    }

    bool ordered = register_writes == 6 && !memcmp(written, "\x04\x05\x06", sizeof written) &&
        keys == 27 && script && pending_frame == 5;
    if (by_counter) {
        W32(GAME_FRAME_COUNTER) = 5;
        script_poll();
    } else {
        script_step(5);
    }
    by_counter = 0;
    khdays_window = NULL;
    return ordered && keys == 28 && !script;
}

int main(int argc, char **argv)
{
    if (argc == 3 && (!strcmp(argv[1], "--watchdog") || !strcmp(argv[1], "--watchdog-live"))) {
        if (configure_watchdog(argv[2]) != 0)
            return 2;
        watchdog_threads_ready = !strcmp(argv[1], "--watchdog-live");
        memcpy(written, "\xaa\xbb\xcc", sizeof written);
        IO8(0) = 0xde;
        IO8(1) = 0xad;
        watchdog(SIGALRM);
        return 1;
    }
    if (argc == 2) {
        script = tmpfile();
        assert(script && fputs(argv[1], script) >= 0);
        rewind(script);
        script_step(4);
        return 0;
    }
    check_capture_arguments();
    char directory[] = "/tmp/ffta2-replay.XXXXXX";
    assert(mkdtemp(directory));
    check_replay_input(directory);
    char nested[sizeof directory + 251], shot[sizeof directory + sizeof "/frame 2.png"];
    char long_shot[sizeof nested + sizeof "/frame 4.png"];
    char component[251];
    memset(component, 'd', sizeof component - 1);
    component[sizeof component - 1] = '\0';
    snprintf(nested, sizeof nested, "%s/%s", directory, component);
    assert(!mkdir(nested, 0700));
    snprintf(shot, sizeof shot, "%s/frame 2.png", directory);
    snprintf(long_shot, sizeof long_shot, "%s/frame 4.png", nested);

    script = tmpfile();
    assert(script);
    assert(fprintf(script, "2 shot %s\r\n2 keys 2065\n2 touch\t42 17\n"
                   "2 vblank 37\n2 sndstatus 4294967295\n2 write 0x04000000 aaBBcc\n"
                   "2 dump 2000400 3 fixture/registers\n2 dump 4000000 3 fixture/mmio\n"
                   "\n3 touch - \n4 shot %s", shot, long_shot) > 0);
    rewind(script);
    script_step(1);
    assert(access(shot, F_OK) == -1 && !keys);
    script_step(2);
    if (!check_png(shot)) {
        char truncated[sizeof directory + sizeof "/frame"];
        snprintf(truncated, sizeof truncated, "%s/frame", directory);
        unlink(truncated);
        unlink(shot);
        assert(!rmdir(nested) && !rmdir(directory));
        fprintf(stderr, "Replay did not write a complete PNG at the requested path.\n");
        return 1;
    }
    assert(keys == 17 && xy == 2 && vblank == 37 && player_status == UINT_MAX);
    assert(touch_down && touch_x == 42 && touch_y == 17);
    assert(!memcmp(written, "\xaa\xbb\xcc", sizeof written));
    assert(access(long_shot, F_OK) == -1);
    script_step(4);
    assert(!touch_down && check_png(long_shot) && !script);
    assert(!unlink(shot) && !unlink(long_shot));
    bool preserved = failed_capture_preserves(shot);
    assert(!rmdir(nested) && !rmdir(directory));
    if (!preserved) {
        fprintf(stderr, "Screenshot write failure damaged the previous PNG.\n");
        return 1;
    }
    bool nested_frame = check_nested_replay(0);
    bool nested_counter = check_nested_replay(1);
    if (!nested_frame || !nested_counter) {
        fprintf(stderr, "Nested replay processing repeated or reordered a register write.\n");
        return 1;
    }
    puts("Replay capture and nested replay ordering passed.");
    return 0;
}
