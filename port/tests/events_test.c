/* LCD edges, IRQ delivery and HBlank DMA through the runtime. */
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>
#include <sys/stat.h>
#include <unistd.h>

#include "arm7.h"
#include "card.h"
#include "events.h"
#include "gpu2d.h"
#include "io.h"
#include "vram.h"
#include "window.h"

#define HDRAW_END 1584u
#define DMA_SOURCE 0x02000400u

static int failures;
static unsigned int last_hofs_at_irq, last_irq;
static unsigned int seen_irqs, first_irq, irq_count, reassert_irq;
static unsigned long long last_irq_at, last_hblank_at;
static unsigned int timer_irq_count, stop_timer_at_irq;
static unsigned long long timer_irq_at[3];

void script_poll(void) {}
void Interrupt_DispatchPendingHandler(void)
{
    unsigned int pending = IO32(0x210) & IO32(0x214);
    last_irq = pending & (0u - pending);
    IO32(0x214) &= ~last_irq;
    if (irq_count++ == 0)
        first_irq = last_irq;
    seen_irqs |= last_irq;
    last_hofs_at_irq = IO16(0x10);
    last_irq_at = events_now();
    if (last_irq == IRQ_HBLANK)
        last_hblank_at = last_irq_at;
    if (last_irq & IRQ_TIMER0) {
        if (timer_irq_count < sizeof timer_irq_at / sizeof *timer_irq_at)
            timer_irq_at[timer_irq_count] = last_irq_at;
        timer_irq_count++;
        if (timer_irq_count == stop_timer_at_irq)
            khdays_io_store(0x04000102, 2, 0);
    }
    if (last_irq & reassert_irq)
        io_raise(reassert_irq);
}

static void expect(const char *name, unsigned long long got, unsigned long long want)
{
    printf("%s: %s (%llu, expected %llu)\n", name, got == want ? "pass" : "FAIL", got, want);
    failures += got != want;
}

static void observe_vblank(unsigned long long frame)
{
    (void)frame;
    unsigned int display = khdays_io_load(0x04000004, 4);
    expect("VBlank callback reads the new scanline", display >> 16, 192);
    expect("VBlank callback reads the new status and VCOUNT match", display & 7, 5);
    /* The hook may enable IRQs through a register write. */
    khdays_io_store(0x04000208, 4, 1);
    expect("LCD interrupts wait for the VBlank callback", seen_irqs & (IRQ_VBLANK | IRQ_VCOUNT), 0);
}

static void advance_from_vblank(unsigned long long frame)
{
    observe_vblank(frame);
    events_spin(LINE_CYCLES);
    expect("nested advancement publishes the next scanline", khdays_io_load(0x04000006, 2), 193);
}

static void backup_request(unsigned int request)
{
    arm7_receive(11u | (1u << 5) | (request << 6));
    if (!(khdays_io_load(0x04000184, 2) & 0x100))
        (void)khdays_io_load(0x04100000, 4);
}

static int check_save(void)
{
    char folder[] = "build/native/test/backup.XXXXXX";
    if (!mkdtemp(folder))
        return -1;
    char path[sizeof folder + sizeof "/save.sav"];
    snprintf(path, sizeof path, "%s/save.sav", folder);
    if (arm7_reset(path, 0))
        return -1;

    const unsigned int block_address = 0x02001000;
    const unsigned int data_address = 0x02001100;
    unsigned int *block = window_host(block_address, 0x18);
    unsigned char *data = window_host(data_address, 1);
    backup_request(0);
    backup_request(block_address);
    block[1] = (16u << 8) | 2u; /* 64 KiB flash backup */
    if (mkfifo(path, 0600))
        return -1;
    alarm(2);
    backup_request(2);
    alarm(0);
    expect("backup rejects a named pipe without blocking", block[0], 1);
    if (unlink(path))
        return -1;

    FILE *short_save = fopen(path, "wb");
    if (!short_save)
        return -1;
    int wrote = fputc(0x4c, short_save);
    if (fclose(short_save) || wrote == EOF)
        return -1;
    backup_request(2);
    expect("backup accepts a short regular file", block[0], 0);
    block[3] = 0;
    block[4] = data_address;
    block[5] = 1;
    backup_request(6);
    expect("backup reads the available byte", *data, 0x4c);
    block[3] = 1;
    backup_request(6);
    expect("backup pads missing bytes with 0xff", *data, 0xff);
    if (unlink(path))
        return -1;

    backup_request(2);
    expect("blank backup starts successfully", block[0], 0);

    block[3] = data_address;
    block[4] = 0;
    block[5] = 1;
    *data = 0x5a;
    if (mkdir(path, 0700))
        return -1;
    backup_request(7);
    expect("backup reports a failed replacement to the ARM9", block[0], 1);
    unsigned int image_size = 0;
    const unsigned char *image = arm7_save_image(&image_size);
    expect("a failed write keeps the last committed image available",
           image && image_size == 65536 && image[0] == 0xff, 1);
    block[3] = 0;
    block[4] = data_address;
    backup_request(6);
    expect("backup reads return the original byte after a failed write", *data, 0xff);
    block[3] = data_address;
    block[4] = 0;
    *data = 0x5a;
    if (rmdir(path) || mkfifo(path, 0600))
        return -1;
    backup_request(7);
    expect("backup rejects a named pipe as a write destination", block[0], 1);
    struct stat st;
    if (lstat(path, &st))
        return -1;
    expect("failed write preserves the named pipe", S_ISFIFO(st.st_mode), 1);
    if (unlink(path))
        return -1;
    block[4] = 1;
    *data = 0x33;
    backup_request(7);
    expect("unrelated backup write succeeds", block[0], 0);
    backup_request(2);
    block[3] = 0;
    block[4] = data_address;
    backup_request(6);
    expect("unrelated write leaves the rejected byte out of the save file", *data, 0xff);
    block[3] = 1;
    backup_request(6);
    expect("unrelated write persists its own byte", *data, 0x33);

    block[3] = data_address;
    block[4] = 0;
    *data = 0x5a;
    backup_request(7);
    expect("retry commits the backup", block[0], 0);

    if (stat(path, &st))
        return -1;
    expect("backup is a raw 64 KiB image", (unsigned long long)st.st_size, 65536);
    backup_request(2);
    block[3] = 0;
    block[4] = data_address;
    *data = 0;
    backup_request(6);
    expect("a fresh backup identify reloads the committed byte", *data, 0x5a);

    struct rlimit limit;
    if (getrlimit(RLIMIT_FSIZE, &limit))
        return -1;
    struct rlimit restricted = limit;
    restricted.rlim_cur = 128;
    void (*handler)(int) = signal(SIGXFSZ, SIG_IGN);
    if (handler == SIG_ERR || setrlimit(RLIMIT_FSIZE, &restricted))
        return -1;
    block[3] = data_address;
    block[4] = 0;
    *data = 0;
    backup_request(8);
    if (setrlimit(RLIMIT_FSIZE, &limit) || signal(SIGXFSZ, handler) == SIG_ERR)
        return -1;
    expect("flash program reports an interrupted file write", block[0], 1);
    image = arm7_save_image(&image_size);
    expect("interrupted file write restores the programmed byte in memory",
           image && image_size == 65536 && image[0] == 0x5a, 1);
    backup_request(2);
    image = arm7_save_image(&image_size);
    expect("interrupted file write preserves the previous cartridge file",
           image && image_size == 65536 && image[0] == 0x5a && image[1] == 0x33, 1);
    if (unlink(path) || rmdir(folder))
        return -1;

    if (arm7_reset("", 0))
        return -1;
    backup_request(0);
    backup_request(block_address);
    block[1] = (16u << 8) | 2u; /* flash backup */
    backup_request(2);
    block[3] = data_address;
    block[4] = 0;
    *data = 0x5a;
    backup_request(7);
    expect("memory-only backup write succeeds", block[0], 0);
    *data = 0x0f;
    backup_request(8);
    expect("memory-only flash program succeeds", block[0], 0);
    image = arm7_save_image(&image_size);
    expect("memory-only backup exposes committed flash bytes",
           image && image_size == 65536 && image[0] == 0x0a, 1);
    return 0;
}

static int check_card_files(void)
{
    char folder[] = "build/native/test/card-files.XXXXXX";
    if (!mkdtemp(folder))
        return -1;
    char path[sizeof folder + sizeof "/input.nds"];
    snprintf(path, sizeof path, "%s/input.nds", folder);
    const unsigned char fixture[] = {1, 2, 3, 4, 5};
    FILE *file = fopen(path, "wb");
    if (!file)
        return -1;
    size_t written = fwrite(fixture, 1, sizeof fixture, file);
    if (fclose(file) || written != sizeof fixture)
        return -1;

    expect("card accepts a regular file", card_load(path) == 0, 1);
    expect("game loader rejects a short file", card_load_game(path) != 0, 1);
    if (unlink(path) || mkdir(path, 0700))
        return -1;
    expect("game loader rejects a directory", card_load_game(path) != 0, 1);
    if (rmdir(path) || mkfifo(path, 0600))
        return -1;
    alarm(2);
    int status = card_load_game(path);
    alarm(0);
    expect("game loader rejects a named pipe without blocking", status != 0, 1);
    alarm(2);
    status = card_load_gates(path);
    alarm(0);
    expect("card gates reject a named pipe without blocking", status != 0, 1);

    unsigned int size = 0;
    const unsigned char *loaded = card_rom(&size);
    expect("failed card loads keep the last regular image",
           size == sizeof fixture && loaded && !memcmp(loaded, fixture, size), 1);
    if (unlink(path))
        return -1;
    file = fopen(path, "w");
    if (!file)
        return -1;
    int wrote = fputs("00000001 2\n", file);
    if (fclose(file) || wrote == EOF)
        return -1;
    expect("card gates accept a regular file", card_load_gates(path) == 0, 1);
    if (unlink(path) || rmdir(folder))
        return -1;
    return 0;
}

static void check_cascaded_timers(void)
{
    const unsigned int previous_ie = IO32(0x210);
    const unsigned int timer2_irq = IRQ_TIMER0 << 2;
    IO32(0x210) = timer2_irq;
    khdays_io_store(0x04000104, 4, 0x0084fffe); /* two timer 0 overflows */
    khdays_io_store(0x04000108, 4, 0x00c4ffff); /* IRQ on the first timer 1 overflow */
    expect("disabled timer stops its cascade", io_timers_next(IO32(0x210)), ~0ull);

    unsigned long long start = events_now();
    khdays_io_store(0x04000100, 4, 0x0081fffd); /* three ticks at 64 cycles */
    events_spin(37);
    khdays_io_store(0x04000100, 2, 0xfffc); /* four ticks after the first overflow */
    last_irq = 0;
    events_halt();
    expect("chained timer wakes halt at its overflow", events_now() - start, (3 + 4) * 64);
    expect("only the last timer in the chain interrupts", last_irq, timer2_irq);

    for (unsigned int n = 0; n < 4; n++)
        khdays_io_store(0x04000102 + n * 4, 2, 0);
    IO32(0x210) = IRQ_TIMER0 << 3;
    const unsigned int controls[] = {0x83, 0x84, 0x84, 0xc4};
    for (unsigned int n = 0; n < 4; n++) {
        unsigned int address = 0x04000100 + n * 4;
        khdays_io_store(address, 4, (controls[n] << 16) | 0xffff);
        khdays_io_store(address, 2, 0);
    }
    expect("a wide reload period keeps the imminent first deadline", io_timers_next(IO32(0x210)), 1024);
    start = events_now();
    events_halt();
    expect("four chained stages can overflow on the first clock tick", events_now() - start, 1024);
    expect("timer deadlines beyond the clock range saturate", io_timers_next(IO32(0x210)), ~0ull);
    for (unsigned int n = 0; n < 4; n++)
        khdays_io_store(0x04000102 + n * 4, 2, 0);
    IO32(0x210) = previous_ie;
}

static void check_spin_timers(void)
{
    const unsigned int previous_ie = IO32(0x210);
    IO32(0x210) = IRQ_TIMER0;
    timer_irq_count = 0;
    unsigned long long start = events_now();
    khdays_io_store(0x04000100, 4, 0x00c0fffb); /* overflow every five cycles */
    expect("masked timer does not set the next deadline", io_timers_next(IRQ_TIMER0 << 1), ~0ull);
    events_spin(17);
    expect("spin delivers each elapsed timer interrupt", timer_irq_count, 3);
    expect("first timer IRQ during spin", timer_irq_at[0], start + 5);
    expect("second timer IRQ during spin", timer_irq_at[1], start + 10);
    expect("third timer IRQ during spin", timer_irq_at[2], start + 15);
    expect("spin advances its full cycle budget", events_now() - start, 17);

    cpu_cpsr_mask = 0x80;
    events_spin(5);
    expect("masked spin defers timer delivery", timer_irq_count, 3);
    expect("masked spin still raises the timer flag", IO32(0x214) & IRQ_TIMER0, IRQ_TIMER0);
    cpu_cpsr_mask = 0;
    events_spin(0);
    expect("a zero-cycle spin can take a pending timer interrupt", timer_irq_count, 4);

    stop_timer_at_irq = timer_irq_count + 1;
    start = events_now();
    events_spin(30);
    expect("a timer handler can stop later overflows during a spin", timer_irq_count, stop_timer_at_irq);
    expect("the timer handler runs with time left in the spin", last_irq_at - start, 3);
    stop_timer_at_irq = 0;
    IO32(0x210) = previous_ie;
}

static void check_bulk_timer_advance(void)
{
    const unsigned int timer_irqs = 7u * IRQ_TIMER0;
    IO32(0x214) &= ~timer_irqs;
    khdays_io_store(0x04000100, 4, 0x00c3ffff); /* first timer starts at 1:1024 */
    khdays_io_store(0x04000104, 4, 0x00c4fff9); /* then one overflow every seven ticks */
    khdays_io_store(0x04000108, 4, 0x00c4fffb); /* then one overflow every five ticks */
    io_timers_advance(7);
    expect("prescaled timer retains a partial tick", khdays_io_load(0x04000100, 2), 0xffff);
    khdays_io_store(0x04000102, 2, 0x00c0); /* retain seven cycles and switch to 1:1 */
    io_timers_advance(~0ull);
    /* (2^64 + 6) / 7 leaves one tick. The quotient leaves three ticks when divided by five. */
    expect("bulk advance preserves the first timer counter", khdays_io_load(0x04000100, 2), 0xffff);
    expect("bulk advance preserves the second timer remainder", khdays_io_load(0x04000104, 2), 0xfffa);
    expect("bulk advance propagates every carry to the third timer", khdays_io_load(0x04000108, 2), 0xfffe);
    expect("bulk advance latches each enabled IRQ", IO32(0x214) & timer_irqs, timer_irqs);
    for (unsigned int n = 0; n < 3; n++)
        khdays_io_store(0x04000102 + n * 4, 2, 0);
    IO32(0x214) &= ~timer_irqs;
}

static void check_simultaneous_irqs(void)
{
    const unsigned int sources = IRQ_HBLANK | IRQ_TIMER0;
    khdays_io_store(0x04000004, 2, 0x10);
    events_wait_line0();
    IO32(0x214) = 0;
    IO32(0x210) = sources;
    irq_count = seen_irqs = timer_irq_count = 0;
    unsigned long long hblank = events_now() + HDRAW_END;
    khdays_io_store(0x04000100, 4, 0x00c00000 | (0x10000 - HDRAW_END));
    events_spin(HDRAW_END + 11);
    expect("one spin delivers both interrupts on a shared edge", irq_count, 2);
    expect("coincident interrupts keep priority order", first_irq, IRQ_HBLANK);
    expect("the timer interrupt shares the HBlank deadline", timer_irq_at[0], hblank);
    expect("both interrupt flags were acknowledged", IO32(0x214) & sources, 0);
    khdays_io_store(0x04000102, 2, 0);

    irq_count = 0;
    reassert_irq = IRQ_HBLANK;
    io_raise(sources);
    alarm(2);
    events_spin(0);
    alarm(0);
    expect("a reasserted priority source defers further dispatch", irq_count, 1);
    expect("reasserted and lower priority flags stay pending", IO32(0x214) & sources, sources);

    reassert_irq = 0;
    events_spin(0);
    expect("the next poll delivers both pending interrupts", irq_count, 3);
    expect("the next poll acknowledges both flags", IO32(0x214) & sources, 0);
}

static int check_dma_timing(void)
{
    enum { CARD_WORDS = 2048 };
    const khdays_ref destination = 0x02010000;
    unsigned int *buffer = window_host(destination, CARD_WORDS * sizeof *buffer);
    unsigned int source_word;
    memcpy(&source_word, window_host(DMA_SOURCE, sizeof source_word), sizeof source_word);
    unsigned long long start = events_now();
    khdays_spin_count = 1023;
    khdays_io_store(0x040000b0, 4, DMA_SOURCE);
    khdays_io_store(0x040000b4, 4, destination);
    khdays_io_store(0x040000b8, 4, 0x84000001); /* immediate, one word */
    expect("memory DMA preserves the CPU polling count", khdays_spin_count, 1023);
    expect("memory DMA consumes no CPU polling time", events_now(), start);
    expect("memory DMA copies the source word", buffer[0], source_word);

    if (setenv("FFTA2_CARD_TIMING", "1", 1) != 0)
        return -1;
    memset(buffer, 0, CARD_WORDS * sizeof *buffer);
    events_wait_line0();
    const unsigned long long delay = (8u + CARD_WORDS * 4u) * 5u;
    events_spin((HDRAW_END + LINE_CYCLES - delay % LINE_CYCLES) % LINE_CYCLES);
    IO32(0x214) = 0;
    IO32(0x210) = IRQ_HBLANK | IRQ_CARD_DONE;
    start = events_now();
    khdays_io_store(0x040000b0, 4, 0x04100010);
    khdays_io_store(0x040000b4, 4, destination);
    khdays_io_store(0x040000b8, 4, 0xaf000001); /* card, fixed word source, repeat */
    khdays_io_store(0x040001a0, 2, 0x4000); /* card completion interrupt */
    khdays_io_store(0x040001a8, 1, 0xb8); /* read the emulated card ID */
    khdays_io_store(0x040001a4, 4, 0x85000000); /* 8192-byte timed transfer */
    khdays_io_store(0x040000c4, 4, 0); /* stopping channel 1 leaves channel 0 armed */
    expect("card DMA waits for the scheduled data", buffer[0], 0);
    expect("an early CPU read leaves the DMA block intact", khdays_vload32(0x04100010), 0xffffffffu);
    expect("the full card block stays queued for DMA", card_words_left(), CARD_WORDS);
    events_spin(delay);
    expect("long card DMA ends at the scheduled cycle", events_now(), start + delay);
    expect("card DMA preserves its coincident HBlank", last_hblank_at, start + delay);
    expect("card DMA still triggers its completion IRQ", last_irq, IRQ_CARD_DONE);
    expect("card completion and HBlank share the edge", last_irq_at, start + delay);
    unsigned int copied = 0;
    for (unsigned int i = 0; i < CARD_WORDS; i++)
        copied += buffer[i] == 0x00007fc2u;
    expect("DMA reads all card words through the I/O register", copied, CARD_WORDS);
    khdays_io_store(0x040000b8, 4, 0);

    start = events_now();
    khdays_spin_count = 1023;
    expect("CPU volatile read still returns the data", khdays_vload32(destination), 0x00007fc2u);
    expect("CPU volatile reads still advance polling time", events_now(), start + LINE_CYCLES / 4);
    return 0;
}

static void check_timed_card_read(void)
{
    const unsigned int busy = 1u << 31, ready = 1u << 23;
    IO32(0x210) = 0;
    IO32(0x214) = 0;
    khdays_io_store(0x040001a8, 1, 0xb8);
    khdays_io_store(0x040001a4, 4, 0x87000000); /* one word is due in 60 cycles */
    events_spin(59);
    expect("early card data reads return the unavailable value", khdays_vload32(0x04100010), 0xffffffffu);
    expect("an early read preserves the busy status", khdays_io_load(0x040001a4, 4) & (busy | ready), busy);
    expect("an early read preserves the pending word", card_words_left(), 1);
    expect("card completion stays clear during an early read", IO32(0x214) & IRQ_CARD_DONE, 0);

    events_spin(1);
    expect("the card marks the word ready at its deadline", khdays_io_load(0x040001a4, 4) & (busy | ready), busy | ready);
    expect("the CPU receives the scheduled card word", khdays_vload32(0x04100010), 0x00007fc2u);
    expect("consuming the last word clears busy and ready", khdays_io_load(0x040001a4, 4) & (busy | ready), 0);
    expect("consuming the last word raises card completion", IO32(0x214) & IRQ_CARD_DONE, IRQ_CARD_DONE);
}

static void check_card_dma_channel_reuse(int disable_first)
{
    const khdays_ref destination = 0x02010000;
    unsigned int *buffer = window_host(destination, 4);
    unsigned int source_word;
    memcpy(&source_word, window_host(DMA_SOURCE, 4), sizeof source_word);
    events_wait_line0();
    IO32(0x210) = 0;
    IO32(0x214) = 0;
    *buffer = 0;

    khdays_io_store(0x040000b0, 4, 0x04100010);
    khdays_io_store(0x040000b4, 4, destination);
    khdays_io_store(0x040000b8, 4, 0xaf000001); /* wait for the card */
    khdays_io_store(0x040001a8, 1, 0xb8);
    khdays_io_store(0x040001a4, 4, 0x87000000); /* four bytes come ready after 60 cycles */
    if (disable_first)
        khdays_io_store(0x040000b8, 4, 0);

    khdays_io_store(0x040000b0, 4, DMA_SOURCE);
    khdays_io_store(0x040000b8, 4, 0x8c000001); /* one word on VBlank */
    events_spin(60);
    expect(disable_first ? "stopping and reusing card DMA leaves the channel waiting"
                         : "changing the active card DMA mode cancels the request", *buffer, 0);
    expect("the reused channel stays enabled until VBlank", khdays_io_load(0x040000b8, 4), 0x8c000001);
    expect("the data remains available after canceling card DMA", card_words_left(), 1);
    expect("the CPU can read the available card word", khdays_io_load(0x04100010, 4), 0x00007fc2u);
    events_spin(192u * LINE_CYCLES - 60);
    expect("the reused channel transfers at VBlank", *buffer, source_word);
}

int main(void)
{
    if (window_init() || window_map(0x05000000, 0x03000000) || vram_init())
        return 2;
    io_reset();
    IO8(0x240) = 0x81;
    vram_control_written();
    unsigned char *tile = window_host(0x06000000, 64);
    unsigned short *palette = window_host(0x05000000, 18);
    unsigned short *source = window_host(DMA_SOURCE, 2 * LINES);
    for (int i = 0; i < 64; i++) tile[i] = (i & 7) + 1;
    for (int i = 1; i <= 8; i++) palette[i] = i;
    for (int i = 0; i < LINES; i++) source[i] = i + 1;
    IO32(0) = (1u << 16) | (1u << 8);
    IO16(0x08) = 0x0180; /* text BG0, map at 0x800 */
    IO16(0x004) = 0x10;  /* enable HBlank IRQ */
    IO32(0x208) = 1;
    IO32(0x210) = IRQ_HBLANK;

    events_spin(HDRAW_END - 1);
    expect("HBlank status clear during draw", IO16(0x004) & 2, 0);
    events_spin(1);
    expect("HBlank status set at dot 1584", IO16(0x004) & 2, 2);
    expect("HBlank interrupts on the first line", last_irq & IRQ_HBLANK, IRQ_HBLANK);
    expect("visible line drawn at HBlank", gpu2d_frame[0][0][0], 2);
    if (failures)
        return 1;        /* old runtimes have no HBlank event for halt */

    khdays_io_store(0x040000b0, 4, DMA_SOURCE);
    khdays_io_store(0x040000b4, 4, 0x04000010);
    khdays_io_store(0x040000b8, 4, 0x92600001); /* HBlank, repeat, reload, 1 halfword */
    expect("arming DMA does not write before the next HBlank", IO16(0x10), 0);
    events_spin(LINE_CYCLES - HDRAW_END);
    expect("HBlank clears on scanline start", IO16(0x004) & 2, 0);
    events_halt();
    expect("halt wakes at the dot of HBlank", events_now(), LINE_CYCLES + HDRAW_END);
    expect("DMA writes before HBlank IRQ dispatch", last_hofs_at_irq, 1);
    expect("DMA does not change the line already drawn", gpu2d_frame[0][1][0], 2);
    events_halt();
    expect("next line uses the previous HBlank write", gpu2d_frame[0][2][0], 4);

    const unsigned int vblank_irqs = IRQ_VBLANK | IRQ_VCOUNT;
    khdays_io_store(0x04000004, 2, 192u << 8 | 0x28);
    IO32(0x210) = vblank_irqs;
    seen_irqs = 0;
    events_on_vblank = observe_vblank;
    const unsigned long long vblank_at = 192u * LINE_CYCLES;
    events_spin(vblank_at - events_now() + 11);
    events_on_vblank = NULL;
    expect("VBlank and VCOUNT interrupts follow the callback", seen_irqs, vblank_irqs);
    expect("spin delivers the LCD interrupts at the VBlank edge", last_irq_at, vblank_at);
    IO32(0x210) = IRQ_HBLANK;
    khdays_io_store(0x04000004, 2, 0x10);
    expect("line 192 begins VBlank without HBlank", IO16(0x004) & 3, 1);
    unsigned int dma_addr = IO32(0xb0);
    last_irq = 0;
    events_halt();
    expect("HBlank during VBlank also interrupts", last_irq & IRQ_HBLANK, IRQ_HBLANK);
    expect("VBlank HBlank status bits", IO16(0x004) & 3, 3);
    expect("HBlank DMA skips VBlank scanlines", IO32(0xb0), dma_addr);

    khdays_io_store(0x040000b8, 4, 0);
    IO32(0) = (1u << 16) | (1u << 10) | 2;
    IO16(0x0c) = 0x0100;  /* affine BG2, map at 0x800 */
    IO16(0x20) = 0x100;   /* identity X */
    khdays_io_store(0x04000028, 4, 0x200);
    events_spin((unsigned long long)LINES * LINE_CYCLES + HDRAW_END - events_now());
    expect("late VBlank affine write latches on line zero", gpu2d_frame[0][0][0], 6);
    events_spin(LINE_CYCLES - HDRAW_END);
    khdays_io_store(0x04000028, 2, 0x400);
    events_halt();
    expect("visible-line affine write changes the internal reference", gpu2d_frame[0][1][0], 10);
    check_cascaded_timers();
    check_spin_timers();
    check_bulk_timer_advance();

    events_wait_line0();
    khdays_io_store(0x04000004, 2, 192u << 8 | 0x28);
    IO32(0x214) = 0;
    IO32(0x210) = vblank_irqs;
    seen_irqs = 0;
    events_on_vblank = advance_from_vblank;
    events_spin(192u * LINE_CYCLES);
    events_on_vblank = NULL;
    expect("nested advancement retains the VBlank edge interrupts", seen_irqs, vblank_irqs);
    expect("returning from the VBlank callback retains the newer scanline", khdays_io_load(0x04000006, 2), 193);
    check_simultaneous_irqs();
    if (check_dma_timing()) {
        perror("DMA timing fixture");
        return 2;
    }
    check_timed_card_read();
    check_card_dma_channel_reuse(1);
    check_card_dma_channel_reuse(0);

    if (check_save()) {
        perror("backup fixture");
        return 2;
    }
    if (check_card_files()) {
        perror("card files fixture");
        return 2;
    }
    return failures != 0;
}
