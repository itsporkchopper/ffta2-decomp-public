/* The ARM7's services (docs/native/design.md "Runtime: ARM7 services"),
 * answered on the host over the modelled IPC registers (io.c): the SDK's
 * own PXI code runs unchanged. A word is tag (bits 0-4), error (bit 5),
 * data (bits 6-31). After khdays-port's port/runtime/core/arm7.c (MIT;
 * port/THIRD_PARTY.md), without its game-specific parts. Tags: 5 RTC,
 * 6 touch panel, 7 sound, 8 power, 11 backup memory, 12 OS, 13 CTRDG. */
#include "arm7.h"

#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "events.h"
#include "file_store.h"
#include "io.h"
#include "snd7_native.h"
#include "snd_runtime.h"
#include "window.h"

#define W32(r) (*(volatile unsigned int *)(khdays_window + (r)))
#define W16(r) (*(volatile unsigned short *)(khdays_window + (r)))
#define W8(r) (*(volatile unsigned char *)(khdays_window + (r)))

enum { TAG_RTC = 5, TAG_TP = 6, TAG_SOUND = 7, TAG_PM = 8, TAG_FS = 11, TAG_OS = 12, TAG_CTRDG = 13 };

static int trace = -1;
static int native_sound;
static void reply(unsigned int tag, unsigned int data, unsigned int err)
{
    if (trace < 0) trace = getenv("FFTA2_TRACE_PXI") != 0;
    if (trace) fprintf(stderr, "pxi arm7->arm9 tag %u data 0x%x err %u\n", tag, data, err);
    io_ipc_push(tag | err << 5 | data << 6);
}

static void refused(unsigned int tag, unsigned int data, const char *what)
{
    fprintf(stderr, "arm7: tag %u data 0x%07x: %s\n", tag, data, what);
    abort();
}

/* sync handshake (PXI_InitFifo): each ARM9 echo is answered by the next
 * value down, so the ARM9 sees it change and, after 16 rounds, 0 again */
static unsigned int sync_out;
void arm7_sync_written(unsigned int value, int irq_request)
{
    (void)irq_request;
    sync_out = (value - 1) & 0xf;
    io_ipc_set_sync(sync_out);
}

/* RTC: the date and time the ARM7 reads into the system area (0x027ffde8),
 * BCD: year, month, day, weekday; hour, minute, second */
static int rtc[6] = {2008, 6, 24, 12, 0, 0}; /* as the headless player (tools/headless/main.cpp) */
void arm7_set_rtc(int y, int mo, int d, int h, int mi, int s)
{
    rtc[0] = y; rtc[1] = mo; rtc[2] = d; rtc[3] = h; rtc[4] = mi; rtc[5] = s;
}
static unsigned int bcd(int v) { return (unsigned int)((v / 10) << 4 | (v % 10)); }
static void rtc_service(unsigned int data, unsigned int err)
{
    unsigned int command = (data >> 8) & 0x7f;
    (void)err;
    int y = rtc[0], m = rtc[1], d = rtc[2];
    int wd = (d + 13 * ((m < 3 ? m + 12 : m) + 1) / 5 + (m < 3 ? y - 1 : y) % 100 + (m < 3 ? y - 1 : y) % 100 / 4
              + (m < 3 ? y - 1 : y) / 400 - 2 * ((m < 3 ? y - 1 : y) / 100) + 6) % 7; /* 0 Sunday */
    if (wd < 0) wd += 7;
    unsigned int date = bcd(y % 100) | bcd(m) << 8 | bcd(d) << 16 | (unsigned int)wd << 24;
    unsigned int time = bcd(rtc[3]) | bcd(rtc[4]) << 8 | bcd(rtc[5]) << 16;
    switch (command) {
    case 0x10: W32(0x027ffde8) = date; W32(0x027ffdec) = time; break; /* date and time */
    case 0x11: W32(0x027ffde8) = date; break;
    case 0x12: W32(0x027ffdec) = time; break;
    case 0x27: break; /* status, alarms: nothing to say */
    default:
        if (command >= 0x20) break; /* writes and alarm settings: accepted, the clock is the host's */
        refused(TAG_RTC, data, "an RTC command not modelled");
    }
    reply(TAG_RTC, command << 8, 0);
}

/* Touch panel: a request is words from start (bit 25) to end (bit 24), its
 * command in bits 8-14 of the first: 0 sample, 1 sample automatically
 * (count in bits 0-7), 2 stop, 3 stability range. A sample is written to
 * 0x027fffaa as x and y 12-bit ADC values with "touched" in bit 24. */
static unsigned int tp_words[4], tp_count, tp_auto;
static int touch_down, touch_x, touch_y;
void arm7_set_touch(int touched, int x, int y)
{
    touch_down = touched; touch_x = x; touch_y = y;
}
static void tp_sample(void)
{
    unsigned int s = 3u << 25; /* no pen: x and y both invalid (bits 25-26), as melonDS reports */
    if (touch_down)
        s = (unsigned int)(touch_x * 16 + 8) | (unsigned int)(touch_y * 16 + 8) << 12 | 1u << 24;
    W16(0x027fffaa) = (unsigned short)s;
    W16(0x027fffac) = (unsigned short)(s >> 16);
}
static void tp_service(unsigned int data, unsigned int err)
{
    (void)err;
    if (data & 0x2000000)
        tp_count = 0;
    if (tp_count < 4)
        tp_words[tp_count++] = data;
    if (!(data & 0x1000000))
        return;
    unsigned int command = (tp_words[0] >> 8) & 0x7f;
    switch (command) {
    case 0: tp_sample(); break;
    case 1: tp_auto = tp_words[0] & 0xff; break;
    case 2: tp_auto = 0; break;
    case 3: break;
    default: refused(TAG_TP, tp_words[0], "a touch panel command not modelled");
    }
    reply(TAG_TP, 0x1000000 | command << 8, 0);
}

static unsigned int xy_buttons = 0;
void arm7_set_xy(unsigned int b) { xy_buttons = b; }

/* the VBlank count the ARM7 keeps at 0x027ffc3c (the game seeds its RNG
 * from it, Rand_Init): melonDS shows 0xea at its frame 240 (counting from
 * its frame 6), and the native boot runs 59 frames ahead of it, so the
 * count starts at 53 here */
static unsigned int vblank_count = 53;
static int vblank_set;

static int vblank_frozen;

void arm7_set_vblank(unsigned int count, int frozen)
{
    vblank_set = 1;
    vblank_count = count;
    vblank_frozen = frozen;
    W32(0x027ffc3c) = count;
}

static void sound_frame(void);

void arm7_frame(void)
{
    if (!vblank_set) {
        /* FFTA2_VBLANK_BASE overrides the start, to line the count up with
         * melonDS at a chosen reader (Rand_Init reads it during boot) */
        const char *base = getenv("FFTA2_VBLANK_BASE");
        if (base)
            vblank_count = (unsigned int)strtoul(base, 0, 0);
        vblank_set = 1;
    }
    W32(0x027ffc3c) = vblank_frozen ? vblank_count : vblank_count++;
    /* EXTKEYIN << 10 as the ARM7 leaves it: X, Y and DEBUG, active low (the
     * pen and the hinge fall off the halfword) */
    W16(0x027fffa8) = (unsigned short)((~xy_buttons & 3) << 10 | 0x2000); /* bit 13: DEBUG released */
    for (unsigned int i = 0; i < tp_auto; i++) {
        tp_sample();
        reply(TAG_TP, 0x10u << 8, 0);
    }
    if (!native_sound)
        sound_frame();
}

/* Sound: silent until the sound phase; a command list counts as run, which
 * moves the shared work's finished-command counter on (command 0x1d names
 * the shared work), what the ARM9 waits for. */
static unsigned int snd_shared;
static int status_driven; /* the player status comes from a replay (arm7_set_player_status) */

void arm7_set_player_status(unsigned int status)
{
    status_driven = 1;
    if (snd_shared)
        W32(snd_shared + 4) = status;
}

/* NitroSDK sound alarms notify the ARM9 when to refill a stream buffer.
 * The ARM7 OS tick is one tick per 64 bus cycles. */
#define SND_ALARMS 8
#define SND_TICK_CYCLES 64ull

typedef struct {
    unsigned int delay, period; /* ARM7 ticks */
    unsigned long long due;     /* bus cycles, or zero when no firing is due */
    unsigned char id;           /* matches the ARM9's callback generation */
    int started;
} SoundAlarm;

static SoundAlarm sound_alarms[SND_ALARMS];

unsigned long long arm7_next_due(unsigned long long now)
{
    if (native_sound) {
        uint64_t due = khdays_snd7_native.next_event();
        return due == UINT64_MAX ? 0 : due > now ? due - now : 1;
    }
    unsigned long long soonest = 0;
    for (int i = 0; i < SND_ALARMS; i++) {
        unsigned long long due = sound_alarms[i].due;
        if (due && (!soonest || due < soonest))
            soonest = due;
    }
    if (!soonest)
        return 0;
    return soonest > now ? soonest - now : 1;
}

void arm7_tick(unsigned long long now)
{
    if (native_sound) {
        khdays_snd7_native.advance(now);
        return;
    }
    for (unsigned int i = 0; i < SND_ALARMS; i++) {
        SoundAlarm *alarm = &sound_alarms[i];
        if (!alarm->due || now < alarm->due)
            continue;
        alarm->due = alarm->period ? alarm->due + alarm->period * SND_TICK_CYCLES : 0;
        reply(TAG_SOUND, i | (unsigned int)alarm->id << 8, 0);
    }
}

static void sound_alarm_timers(unsigned int mask, int start)
{
    unsigned long long tick = events_now() / SND_TICK_CYCLES;
    for (unsigned int i = 0; i < SND_ALARMS; i++) {
        if (!(mask & (1u << i)))
            continue;
        SoundAlarm *alarm = &sound_alarms[i];
        if (start) {
            alarm->started = 1;
            alarm->due = (tick + alarm->delay + 1) * SND_TICK_CYCLES;
        } else if (alarm->started) {
            alarm->started = 0;
            alarm->due = 0;
            alarm->id++;
        }
    }
}

/* How long a sequence plays, without playing it (until the ARM7 sequencer
 * of Phase 4): every track walked from the SSEQ commands (notes in wait
 * mode and rests advance it; tempo changes the rate, 48 ticks a quarter
 * note; calls, opened tracks and counted loops followed), the longest track
 * being the sequence. A backward jump or an endless loop never ends (music).
 * Returns seconds, or a negative number for never. */
static unsigned int seq_base_of[16], seq_offset_of[16];
static unsigned long long player_end_frame[16];
static unsigned long long sound_frames;

static unsigned int rd8(unsigned int a) { return *(const unsigned char *)window_host(a, 1); }
static unsigned int varlen(unsigned int *pc)
{
    unsigned int v = 0, b;
    do {
        b = rd8((*pc)++);
        v = v << 7 | (b & 0x7f);
    } while ((b & 0x80) && v < (1u << 24));
    return v;
}

static double track_seconds(unsigned int base, unsigned int pc, int depth, double *longest)
{
    double t = 0, rate = 120.0 * 48 / 60; /* ticks a second at 120 BPM */
    int wait_mode = 1;
    unsigned int call_stack[4], loop_start[4], loop_left[4];
    int calls = 0, loops = 0;
    for (int steps = 0; steps < 200000; steps++) {
        unsigned int at = pc, op = rd8(pc++);
        if (op == 0xa2) /* "if": the next command may be skipped; count it as run */
            op = rd8(pc++);
        int random = 0, variable = 0;
        if (op == 0xa0) { random = 1; op = rd8(pc++); }
        else if (op == 0xa1) { variable = 1; op = rd8(pc++); }
        /* the last argument of a modified command is a random range (4 bytes) or a variable (1) */
#define LAST(n) do { if (random) { pc += 4; } else if (variable) { pc += 1; } else { pc += (n); } } while (0)
        if (op < 0x80) { /* note: key, velocity, duration */
            pc++;
            unsigned int d = random ? (pc += 4, 0) : variable ? (pc += 1, 0) : varlen(&pc);
            if (wait_mode) t += d / rate;
            continue;
        }
        switch (op) {
        case 0x80: { unsigned int d = random ? (pc += 4, 0) : variable ? (pc += 1, 0) : varlen(&pc); t += d / rate; break; }
        case 0x81: if (random) pc += 4; else if (variable) pc += 1; else varlen(&pc); break;
        case 0x93: { /* open track: number, 24-bit offset */
            unsigned int off = rd8(pc + 1) | rd8(pc + 2) << 8 | rd8(pc + 3) << 16;
            pc += 4;
            if (depth < 16) {
                double sub = track_seconds(base, base + off, depth + 1, longest);
                if (sub < 0) return -1;
                if (t + sub > *longest) *longest = t + sub;
            }
            break;
        }
        case 0x94: { /* jump: backward means a loop forever */
            unsigned int to = base + (rd8(pc) | rd8(pc + 1) << 8 | rd8(pc + 2) << 16);
            if (to <= at) return -1;
            pc = to;
            break;
        }
        case 0x95: { /* call */
            unsigned int to = base + (rd8(pc) | rd8(pc + 1) << 8 | rd8(pc + 2) << 16);
            if (calls < 4) call_stack[calls++] = pc + 3;
            pc = to;
            break;
        }
        case 0xfd: if (calls) pc = call_stack[--calls]; break; /* return */
        case 0xd4: { /* loop start: a count, 0 forever */
            unsigned int n = random ? (pc += 4, 1) : variable ? (pc += 1, 1) : rd8(pc++);
            if (n == 0) return -1;
            if (loops < 4) { loop_start[loops] = pc; loop_left[loops] = n; loops++; }
            break;
        }
        case 0xfc: /* loop end */
            if (loops && --loop_left[loops - 1] > 0) pc = loop_start[loops - 1];
            else if (loops) loops--;
            break;
        case 0xc7: wait_mode = rd8(pc++) != 0; break;
        case 0xe1: { unsigned int bpm = rd8(pc) | rd8(pc + 1) << 8; pc += 2; if (bpm) rate = bpm * 48.0 / 60; break; }
        case 0xe0: case 0xe3: LAST(2); break;
        case 0xfe: pc += 2; break; /* the tracks to allocate */
        case 0xff: /* end of track */
            if (t > *longest) *longest = t;
            return t;
        default:
            if (op >= 0xb0 && op <= 0xbd) { pc += 1; LAST(2); }        /* variable ops: index, s16 */
            else if (op >= 0xc0 && op <= 0xdf) { LAST(1); }            /* one-byte parameters */
            else return t > *longest ? (*longest = t) : t;              /* unknown: stop the walk */
        }
#undef LAST
    }
    return -1;
}

static double sequence_seconds(unsigned int base, unsigned int offset)
{
    if (!base || base < 0x02000000u || base >= 0x02400000u)
        return -1;
    double longest = 0;
    double t = track_seconds(base, base + offset, 0, &longest);
    if (t < 0)
        return -1;
    return longest > t ? longest : t;
}

/* once a frame: a player whose sequence has run out stops (not in a replay,
 * which sets the status melonDS had) */
static void sound_frame(void)
{
    sound_frames++;
    if (!snd_shared || status_driven)
        return;
    unsigned int st = W32(snd_shared + 4);
    for (int p = 0; p < 16; p++)
        if ((st & (1u << p)) && player_end_frame[p] && sound_frames >= player_end_frame[p]) {
            st &= ~(1u << p);
            player_end_frame[p] = 0;
        }
    W32(snd_shared + 4) = st;
}
static void sound_service(unsigned int data, unsigned int err)
{
    (void)err;
    if (data == 0)
        return;
    unsigned int list = data;
    /* each command: next, id, args (src/main/SND_StopSeq.c and its
     * siblings push 1 stop, 2 prepare, 3 start prepared; 0 starts at once).
     * A started sequence's player stays active in the shared work's player
     * status (+4) until stopped: NNSi_SndPlayerMain frees a player whose
     * bit is clear. With no sequencer, a sequence that would end by itself
     * on the DS stays active here (Phase 4). */
    unsigned int started = 0, stopped = 0;
    for (unsigned int c = list; c; c = W32(c)) {
        unsigned int id = W32(c + 4), player = W32(c + 8) & 15;
        if (id == 0x1d)
            snd_shared = W32(c + 8);
        else if (id == 0x12) { /* SND_SetupAlarm */
            unsigned int index = W32(c + 8);
            if (index < SND_ALARMS)
                sound_alarms[index] = (SoundAlarm){
                    .delay = W32(c + 12),
                    .period = W32(c + 16),
                    .id = (unsigned char)W32(c + 20),
                };
        } else if (id == 0x0c || id == 0x0d) { /* SND_StartTimer / SND_StopTimer */
            sound_alarm_timers(W32(c + 16), id == 0x0c);
        }
        if (id == 0 || id == 2) { /* start or prepare: player, sequence data, offset, bank */
            seq_base_of[player] = W32(c + 12);
            seq_offset_of[player] = W32(c + 16);
        }
        if (id == 0 || id == 3) {
            double secs = sequence_seconds(seq_base_of[player], seq_offset_of[player]);
            /* the DS's frame rate; a sequence that never ends keeps its player */
            player_end_frame[player] = secs < 0 ? 0 : sound_frames + 1 + (unsigned long long)(secs * 59.8261);
        }
        if (id == 0 || id == 3)
            started |= 1u << player, stopped &= ~(1u << player);
        else if (id == 1)
            stopped |= 1u << player, started &= ~(1u << player);
    }
    if (snd_shared) {
        W32(snd_shared) = W32(snd_shared) + 1;
        if (!status_driven)
            W32(snd_shared + 4) = (W32(snd_shared + 4) | started) & ~stopped;
    }
}

/* Power management: requests from start (bit 25) to end (bit 24); each
 * answered with success. */
static unsigned int pm_first;
static void pm_service(unsigned int data, unsigned int err)
{
    (void)err;
    if (data & 0x2000000)
        pm_first = data;
    if (data & 0x1000000)
        reply(TAG_PM, (pm_first >> 8 & 0x7f) << 8, 0);
}

/* Backup memory (CARDi_Request): a request number with the error bit set
 * (0 INIT, then the shared command block's address; 2 IDENTIFY, 6 read,
 * 7 write, 8 program, 9 verify); the result in the block's first word. */
static unsigned int card_cmd, card_expect_address, backup_size, backup_device;
static unsigned char *backup;
static char save_path[PATH_MAX];
#define CARD_CMD(o) W32(card_cmd + (o))

const unsigned char *arm7_save_image(unsigned int *size)
{
    *size = backup_size;
    return backup;
}

static unsigned int write_backup(unsigned int src, unsigned int dst, unsigned int len, int program_flash)
{
    unsigned char *destination = backup + dst;
    unsigned char *previous = NULL;
    if (save_path[0] && len) {
        previous = malloc(len);
        if (!previous)
            return 1;
        memcpy(previous, destination, len);
    }
    for (unsigned int i = 0; i < len; i++) {
        unsigned char value = W8(src + i);
        destination[i] = program_flash ? (unsigned char)(destination[i] & value) : value;
    }

    unsigned int result = 0;
    if (save_path[0] && file_store(save_path, backup, backup_size) != 0) {
        perror(save_path);
        if (previous)
            memcpy(destination, previous, len);
        result = 1;
    }
    free(previous);
    return result;
}

static int load_backup(unsigned char *image, size_t size)
{
    if (!save_path[0])
        return 0;
    /* Reject nonregular paths without waiting for a named pipe's writer. */
    int fd = open(save_path, O_RDONLY | O_NONBLOCK | O_CLOEXEC);
    if (fd < 0)
        return errno == ENOENT ? 0 : -1;

    int error = 0;
    struct stat info;
    if (fstat(fd, &info) != 0)
        error = errno;
    else if (!S_ISREG(info.st_mode))
        error = EINVAL;
    while (!error && size) {
        ssize_t count = read(fd, image, size);
        if (count == 0)
            break;
        if (count < 0) {
            if (errno != EINTR)
                error = errno;
            continue;
        }
        image += count;
        size -= (size_t)count;
    }
    if (close(fd) != 0 && !error)
        error = errno;
    if (!error)
        return 0;
    errno = error;
    return -1;
}

static void fs_service(unsigned int data, unsigned int err)
{
    unsigned int result = 0;
    if (!err)
        return;
    if (card_expect_address) {
        card_cmd = data;
        card_expect_address = 0;
        reply(TAG_FS, 0, 1);
        return;
    }
    unsigned int src = CARD_CMD(0x0c), dst = CARD_CMD(0x10), len = CARD_CMD(0x14);
    switch (data) {
    case 0: card_expect_address = 1; return;
    case 2: {
        unsigned int type = CARD_CMD(0x04);
        unsigned int exponent = type >> 8 & 0xff;
        if (exponent >= 32) { result = 2; break; }
        unsigned int size = 1u << exponent;
        unsigned char *image = malloc(size);
        if (!image) { result = 1; break; }
        memset(image, 0xff, size);
        if (load_backup(image, size) != 0) {
            perror(save_path);
            free(image);
            result = 1;
            break;
        }
        free(backup);
        backup = image;
        backup_size = size;
        backup_device = type & 0xff;
        break;
    }
    case 6:
        if (!backup || src > backup_size || len > backup_size - src) { result = 2; break; }
        for (unsigned int i = 0; i < len; i++) W8(dst + i) = backup[src + i];
        break;
    case 7: case 8:
        if (!backup || dst > backup_size || len > backup_size - dst) { result = 2; break; }
        result = write_backup(src, dst, len, data == 8 && backup_device == 2);
        break;
    case 9:
        if (!backup || dst > backup_size || len > backup_size - dst) { result = 2; break; }
        for (unsigned int i = 0; i < len; i++)
            if (backup[dst + i] != W8(src + i)) { result = 1; break; }
        break;
    default:
        fprintf(stderr, "arm7: backup request %u not modelled: CARD_RESULT_UNSUPPORTED\n", data);
        result = 3;
    }
    CARD_CMD(0x00) = result;
    reply(TAG_FS, data, 1);
}

static void os_service(unsigned int data, unsigned int err)
{
    (void)err;
    refused(TAG_OS, data, "an OS message (system reset) not modelled");
}

static void ctrdg_service(unsigned int data, unsigned int err)
{
    (void)err;
    (void)data;
    reply(TAG_CTRDG, 1, 0); /* no cartridge in the GBA slot */
}

static void (*const services[32])(unsigned int, unsigned int) = {
    [TAG_RTC] = rtc_service, [TAG_TP] = tp_service, [TAG_SOUND] = sound_service, [TAG_PM] = pm_service,
    [TAG_FS] = fs_service, [TAG_OS] = os_service, [TAG_CTRDG] = ctrdg_service,
};

int arm7_reset(const char *path, int sound)
{
    if (path && strlen(path) >= sizeof save_path) {
        fprintf(stderr, "arm7: save path is too long\n");
        return -1;
    }
    strcpy(save_path, path ? path : "");
    tp_count = tp_auto = 0;
    snd_shared = card_cmd = card_expect_address = pm_first = 0;
    memset(sound_alarms, 0, sizeof sound_alarms);
    sync_out = 0;
    io_ipc_set_sync(0);
    /* the ARM7's ready callbacks (PXI_IsCallbackReady reads 0x027ffc00 + 0x388 + 4 * proc) */
    unsigned int ready = 0;
    for (int t = 0; t < 32; t++)
        if (services[t])
            ready |= 1u << t;
    W32(0x027ffc00 + 0x388 + 4) = ready;
    native_sound = sound && snd_start(reply, events_now());
    return sound && !native_sound ? -1 : 0;
}

void arm7_receive(unsigned int word)
{
    unsigned int tag = word & 0x1f, err = (word >> 5) & 1, data = word >> 6;
    if (trace < 0) trace = getenv("FFTA2_TRACE_PXI") != 0;
    if (trace) fprintf(stderr, "pxi arm9->arm7 tag %u data 0x%x err %u\n", tag, data, err);
    if (!services[tag]) {
        fprintf(stderr, "arm7: no service for tag %u (data 0x%x)\n", tag, data);
        abort();
    }
    if (tag == TAG_SOUND && native_sound)
        khdays_snd7_native.word(data, err);
    else
        services[tag](data, err);
}
