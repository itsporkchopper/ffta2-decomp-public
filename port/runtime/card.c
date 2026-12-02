/* The game card (GBATEK "DS Cartridge Protocol"): the ARM9 writes an
 * 8-byte command at 0x040001a8 and starts it in ROMCTRL (0x040001a4, bit
 * 31); the block (ROMCTRL bits 24-26) comes out word by word at
 * 0x04100010, bit 23 set while a word is ready, or by a DMA channel armed
 * for the card. Command 0xB7 (read, address big-endian in bytes 1-4) reads
 * the ROM file; the ROM's chip ID command (0xB8) answers a fixed ID. */
#include "card.h"

#include <CommonCrypto/CommonDigest.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "io.h"
#include "events.h"
#include "file_store.h"
#include "window.h"

static unsigned char *rom;
static unsigned int rom_size;
static unsigned int pos, left, cmd, address;
static int armed = -1; /* a DMA channel waiting for the card */
/* timing: a block is ready `delay` bus cycles after its start (ROMCTRL bit
 * 27 picks 8 or 5 cycles a byte; gap1 in bits 0-12 and the 8 command bytes
 * before the data); until then no data word is ready */
static unsigned long long ready_at;
static int pending;
/* off by default: the constants are not calibrated against melonDS yet
 * (FFTA2_CARD_TIMING=1 turns it on) */
static int timing = -1;

#define CHIP_ID 0x00007fc2u /* as melonDS reports it (boot.c writes the same) */

enum { USA_ROM_SIZE = 128 * 1024 * 1024 };

static int rom_matches_usa(const unsigned char *data, unsigned int size)
{
    static const unsigned char expected[CC_SHA256_DIGEST_LENGTH] = {
        0x3b, 0x5d, 0x46, 0x9a, 0xae, 0x5d, 0x35, 0x1d, 0xe3, 0x1a, 0x89, 0xcf, 0x2b, 0xf5, 0x92, 0xc9,
        0x8c, 0xb5, 0xb6, 0x8c, 0xb4, 0xef, 0xc3, 0x0b, 0x34, 0x42, 0x6a, 0x11, 0x9f, 0xee, 0x23, 0x72,
    };
    unsigned char digest[CC_SHA256_DIGEST_LENGTH];
    return size == USA_ROM_SIZE && CC_SHA256(data, size, digest) &&
        memcmp(expected, digest, sizeof expected) == 0;
}

static int load_card(const char *path, int verify)
{
    off_t size;
    FILE *file = file_open_regular(path, &size);
    if (!file) {
        perror(path);
        return -1;
    }
    unsigned char *data = NULL;
    if (size > 0 && size <= UINT_MAX && (!verify || size == USA_ROM_SIZE)) {
        data = malloc((size_t)size);
        if (data && (fread(data, 1, (size_t)size, file) != (size_t)size ||
                     fgetc(file) != EOF || ferror(file))) {
            free(data);
            data = NULL;
        }
    }
    int close_error = fclose(file);
    if (!data || close_error || (verify && !rom_matches_usa(data, (unsigned int)size))) {
        fprintf(stderr, "card: %s: %s\n", path, verify ? "expected a matching FFTA2 USA ROM" : "could not read ROM");
        free(data);
        return -1;
    }
    free(rom);
    rom = data;
    rom_size = (unsigned int)size;
    return 0;
}

int card_load(const char *path) { return load_card(path, 0); }
int card_load_game(const char *path) { return load_card(path, 1); }

const unsigned char *card_rom(unsigned int *size)
{
    if (size)
        *size = rom_size;
    return rom;
}

static int card_data_ready(void)
{
    return left && !pending;
}

unsigned int card_romctrl(unsigned int romctrl)
{
    romctrl &= ~((1u << 23) | (1u << 31));
    if (left)
        romctrl |= 1u << 31;
    if (card_data_ready())
        romctrl |= 1u << 23;
    return romctrl;
}

/* --card-gates FILE (a replay, tools/native/run_movie.py --card): "ADDR
 * COUNT" per melonDS card read, in its order. A read of ADDR waits until
 * the game's frame count reaches the next nearby COUNT listed for ADDR.
 * Native loads would otherwise finish early. Each address keeps its own
 * queue so reads only one side makes do not block other addresses. An
 * extra read of a queued address can happen long before the next recorded
 * read of it. Only match reads up to one game second ahead, leaving more
 * distant entries available to match their own load. */
#define GAME_FRAME_COUNTER 0x02126000u
#define MAX_GATE_LEAD 60u
static struct gate { unsigned int address, count, seq; } *gates;
static int ngates;
static int *group_next; /* at each address's first gate (in sorted order): its next unused one */
static unsigned int stalled_at = ~0u; /* a count the main thread was found blocked at */

static int gate_order(const void *a, const void *b)
{
    const struct gate *x = a, *y = b;
    if (x->address != y->address)
        return x->address < y->address ? -1 : 1;
    return x->seq < y->seq ? -1 : x->seq > y->seq;
}

static int parse_gate(const char *row, struct gate *entry)
{
    const char whitespace[] = " \t\r\n\v\f";
    const char *start = row + strspn(row, whitespace);
    if (!*start)
        return 0;
    char *end;
    errno = 0;
    unsigned long address = strtoul(start, &end, 16);
    const char *frame = end + strspn(end, whitespace);
    if (*start == '-' || end == start || errno == ERANGE || address > UINT_MAX ||
        frame == end || *frame == '-')
        return -1;
    unsigned long count = strtoul(frame, &end, 10);
    if (end == frame || errno == ERANGE || count > UINT_MAX || end[strspn(end, whitespace)])
        return -1;
    entry->address = (unsigned int)address;
    entry->count = (unsigned int)count;
    return 1;
}

int card_load_gates(const char *path)
{
    FILE *f = file_open_regular(path, NULL);
    if (!f) {
        perror(path);
        return -1;
    }
    struct gate *loaded = NULL;
    int loaded_count = 0, capacity = 0;
    char *line = NULL;
    size_t line_capacity = 0, line_number = 0;
    ssize_t size;
    while ((size = getline(&line, &line_capacity, f)) >= 0) {
        line_number++;
        struct gate entry;
        int parsed = parse_gate(line, &entry);
        if (parsed < 0 || memchr(line, '\0', (size_t)size)) {
            fprintf(stderr, "Invalid card gate row %zu in %s\n", line_number, path);
            goto discard;
        }
        if (!parsed)
            continue;
        if (loaded_count == capacity) {
            if (capacity > INT_MAX / 2) {
                errno = EOVERFLOW;
                goto io_failure;
            }
            capacity = capacity ? capacity * 2 : 4096;
            struct gate *larger = realloc(loaded, sizeof *loaded * (size_t)capacity);
            if (!larger)
                goto io_failure;
            loaded = larger;
        }
        entry.seq = (unsigned int)loaded_count;
        loaded[loaded_count++] = entry;
    }
    if (ferror(f) || !feof(f))
        goto io_failure;
    int close_error = fclose(f);
    f = NULL;
    if (close_error)
        goto io_failure;

    int *next = NULL;
    if (loaded_count) {
        next = malloc(sizeof *next * (size_t)loaded_count);
        if (!next)
            goto io_failure;
        qsort(loaded, (size_t)loaded_count, sizeof *loaded, gate_order);
        for (int i = 0; i < loaded_count; i++)
            next[i] = i;
    }
    free(gates);
    free(group_next);
    gates = loaded;
    group_next = next;
    ngates = loaded_count;
    stalled_at = ~0u;
    free(line);
    return 0;

io_failure:
    perror(path);
discard:
    if (f)
        fclose(f);
    free(line);
    free(loaded);
    return -1;
}

/* Consume the next unused gate if it is close enough to wait for. */
static int next_gate(unsigned int address, unsigned int now)
{
    int lo = 0, hi = ngates;
    while (lo < hi) { /* the address's first gate */
        int mid = (lo + hi) / 2;
        if (gates[mid].address < address)
            lo = mid + 1;
        else
            hi = mid;
    }
    if (lo >= ngates || gates[lo].address != address)
        return -1;
    int pick = group_next[lo];
    if (pick >= ngates || gates[pick].address != address)
        return -1; /* all used */
    unsigned int want = gates[pick].count;
    int too_early = want > now && want - now > MAX_GATE_LEAD;
    if (getenv("FFTA2_TRACE_GATES"))
        fprintf(stderr, "gate %08x want %u now %u%s\n", address, want, now,
                too_early ? " (skipped)" : "");
    if (too_early)
        return -1;
    group_next[lo] = pick + 1;
    return pick;
}

static void gate(unsigned int address)
{
    if (!ngates)
        return;
    const volatile unsigned int *counter = (volatile unsigned int *)window_host(GAME_FRAME_COUNTER, 4);
    unsigned int now = *counter;
    int pick = next_gate(address, now);
    if (pick < 0)
        return;
    unsigned int want = gates[pick].count;
    if (now == stalled_at)
        return;
    if (getenv("FFTA2_TRACE_CARD") && want > now)
        fprintf(stderr, "card: read %08x waits for count %u (now %u, frame %llu)\n", address, want,
                now, events_frame());
    /* a read the main thread waits for itself cannot wait for the count:
     * give up once the count has not moved for a few frames */
    unsigned int last = now;
    unsigned long long since = events_frame();
    while ((now = *counter) < want) {
        if (now != last) {
            last = now;
            since = events_frame();
        } else if (events_frame() - since > 3) {
            if (getenv("FFTA2_TRACE_CARD"))
                fprintf(stderr, "card: gate for %08x (count %u) gave up at count %u\n", address, want, now);
            stalled_at = now;
            return;
        }
        if (cpu_cpsr_mask & 0x80) { /* IRQs masked here: nothing could advance the count */
            static int said;
            if (!said++)
                fprintf(stderr, "card: a gated read with IRQs masked; not waiting\n");
            return;
        }
        events_halt();
        events_poll();
    }
}

void card_romctrl_written(unsigned int romctrl, const unsigned char *command)
{
    if ((romctrl & 0x80000000u) && command[0] == 0xb7)
        gate((unsigned int)command[1] << 24 | command[2] << 16 | command[3] << 8 | command[4]);
    if (!(romctrl & 0x80000000u))
        return;
    unsigned int bs = (romctrl >> 24) & 7;
    left = bs == 0 ? 0 : bs == 7 ? 4 : 0x100u << bs;
    cmd = command[0];
    address = (unsigned int)command[1] << 24 | command[2] << 16 | command[3] << 8 | command[4];
    pos = 0;
    if (getenv("FFTA2_TRACE_CARD"))
        fprintf(stderr, "card: cmd %02x addr 0x%08x bytes %u romctrl 0x%08x dma %d\n", cmd, address, left, romctrl, armed);
    if (cmd != 0xb7 && cmd != 0xb8) {
        fprintf(stderr, "card: command 0x%02x not modelled\n", cmd);
        abort();
    }
    if (left == 0) {
        if (IO16(0x1a0) & 0x4000)
            io_raise(IRQ_CARD_DONE);
        return;
    }
    if (timing < 0)
        timing = getenv("FFTA2_CARD_TIMING") != 0;
    if (timing) {
        unsigned int per_byte = (romctrl & (1u << 27)) ? 8 : 5;
        ready_at = events_now() + (unsigned long long)(8 + (romctrl & 0x1fff) + left) * per_byte;
        pending = 1;
        return;
    }
    if (armed >= 0) { /* a DMA armed before the command starts now */
        int n = armed;
        armed = -1;
        card_dma_run(n);
    }
}


unsigned long long card_next_due(unsigned long long now)
{
    if (!pending)
        return 0;
    return ready_at > now ? ready_at - now : 1;
}

void card_tick(unsigned long long now)
{
    if (!pending || now < ready_at)
        return;
    pending = 0;
    if (armed >= 0) {
        int n = armed;
        armed = -1;
        card_dma_run(n);
    }
}

unsigned int card_read_data(void)
{
    unsigned int v = 0xffffffffu;
    if (!card_data_ready())
        return v;
    if (cmd == 0xb8) {
        v = CHIP_ID;
    } else {
        unsigned int at = address + pos;
        if (at < 0x8000)
            at = 0x8000 + (at & 0x1ff); /* the secure area reads as its mirror */
        if (at + 4 <= rom_size)
            memcpy(&v, rom + at, 4);
    }
    pos += 4;
    left -= 4;
    if (!left && (IO16(0x1a0) & 0x4000))
        io_raise(IRQ_CARD_DONE);
    return v;
}

unsigned int card_words_left(void)
{
    return left / 4;
}

void card_dma_armed(int channel)
{
    if (card_data_ready())
        card_dma_run(channel);
    else
        armed = channel;
}

void card_dma_disarm(int channel)
{
    if (armed == channel)
        armed = -1;
}
