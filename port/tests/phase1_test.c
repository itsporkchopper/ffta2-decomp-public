/* Phase 1 exit test (docs/native/roadmap.md): rewritten game functions run
 * natively on the window, on a stack inside it, and give the DS's results.
 *   sh tools/native/phase1_test.sh */
#include <pthread.h>
#include <signal.h>
#include <unistd.h>
#include <execinfo.h>
#include <sys/ucontext.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "window.h"
#include "io_math.h"

/* the I/O model for this test: the maths unit, other registers logged */
static unsigned int io_log_count;

/* This fixture has no event scheduler. */
unsigned int khdays_spin_count;

void khdays_spin_tick(void)
{
    khdays_spin_count = 0;
}

unsigned int khdays_io_load(khdays_ref a, unsigned int size)
{
    if (getenv("IO_TRACE"))
        fprintf(stderr, "  load%u 0x%08x\n", size * 8, a);
    if (io_math_owns(a))
        return io_math_load(a, size);
    io_log_count++;
    return 0;
}
void khdays_io_store(khdays_ref a, unsigned int size, unsigned int value)
{
    if (getenv("IO_TRACE"))
        fprintf(stderr, "  store%u 0x%08x = 0x%x\n", size * 8, a, value);
    if (io_math_owns(a)) {
        io_math_store(a, size, value);
        return;
    }
    io_log_count++;
    printf("  io store %u bytes 0x%08x = 0x%x\n", size, a, value);
}

/* the game's functions as the rewrite declares them */
extern void Rand_Init(void);
extern unsigned int Rand_NextU32(void);
extern void VEC_CrossProduct(khdays_ref a, khdays_ref b, khdays_ref dst);
extern int FX_Div(int numer, int denom);
extern void GX_SetBankForLCDC(int bank);
extern int khdays_ds_sprintf(khdays_ref block); /* variadic: its arguments in a block */
extern int OS_SPrintf(khdays_ref block);

static int failures;
#define CHECK(cond, ...) do { if (!(cond)) { failures++; printf("FAIL: " __VA_ARGS__); printf("\n"); } \
                              else { printf("ok:   " __VA_ARGS__); printf("\n"); } } while (0)

static void *run(void *arg)
{
    (void)arg;
    /* Rand: the 64-bit LCG seeded from the word at 0x027ffc3c (a main RAM mirror) */
    *(unsigned int *)window_host(0x023ffc3c, 4) = 0x12345678; /* written through the physical address */
    Rand_Init();
    unsigned long long state = 0x12345678ull;
    int same = 1;
    for (int i = 0; i < 4; i++) {
        state = state * 0x5d588b656c078965ull + 0x269ec3ull;
        if (Rand_NextU32() != (unsigned int)(state >> 32))
            same = 0;
    }
    CHECK(same, "Rand_Init/Rand_NextU32 follow the LCG from the mirrored seed");

    /* VEC_CrossProduct: struct pointers as references, 64-bit products */
    int *v = window_host(0x023f0000, 36);
    int a[3] = {0x1000, 0, 0}, b[3] = {0, 0x1000, 0};
    memcpy(v, a, 12);
    memcpy(v + 3, b, 12);
    VEC_CrossProduct(0x023f0000, 0x023f000c, 0x023f0018);
    CHECK(v[6] == 0 && v[7] == 0 && v[8] == 0x1000, "VEC_CrossProduct x*y = z (%d %d %d)", v[6], v[7], v[8]);

    /* FX_Div: the hardware divider through volatile register accesses */
    int q = FX_Div(3 << 12, 2 << 12);
    if (getenv("IO_TRACE")) {
        extern void FX_DivAsync(int, int);
        extern int FX_GetDivResult(void);
        FX_DivAsync(3 << 12, 2 << 12);
        unsigned long long v = khdays_vload64(0x040002a0u);
        fprintf(stderr, "  vload64 = 0x%llx, FX_GetDivResult = 0x%x\n", v, FX_GetDivResult());
    }
    CHECK(q == 0x1800, "FX_Div(3, 2) = 1.5 through the divider registers (0x%x)", q);

    /* the variadic block ABI: OS_SPrintf(dst, fmt, ...) reads its arguments
     * from a block of 4-byte slots, as on the DS's stack */
    strcpy(window_host(0x023f0100, 16), "%d-%x-%s");
    strcpy(window_host(0x023f0120, 8), "ok");
    unsigned int *blk = window_host(0x023f0200, 20);
    blk[0] = 0x023f0140; blk[1] = 0x023f0100; blk[2] = (unsigned int)-12; blk[3] = 0xbeef; blk[4] = 0x023f0120;
    int n = OS_SPrintf(0x023f0200);
    const char *got = window_host(0x023f0140, 32);
    CHECK(n == 11 && strcmp(got, "-12-beef-ok") == 0, "OS_SPrintf through the block ABI: \"%s\" (%d)", got, n);

    /* a function reference: the DS address resolves through the table */
    unsigned int (*fn)(void) = (unsigned int (*)(void))khdays_function(0x0201eb88u);
    CHECK(fn == Rand_NextU32, "function reference 0x0201eb88 is Rand_NextU32");

    /* a register write reaches the I/O model, not memory */
    unsigned int before = io_log_count;
    GX_SetBankForLCDC(1);
    CHECK(io_log_count > before, "GX_SetBankForLCDC writes through khdays_io_store");
    return 0;
}

static void fault(int sig, siginfo_t *si, void *ctx)
{
    unsigned char *a = si->si_addr;
    fprintf(stderr, "signal %d at host %p", sig, si->si_addr);
    if (a >= khdays_window && a < khdays_window + WINDOW_SIZE)
        fprintf(stderr, " = DS 0x%08x", (unsigned int)(a - khdays_window));
    ucontext_t *uc = ctx;
    fprintf(stderr, "\npc 0x%llx lr 0x%llx\n", (unsigned long long)uc->uc_mcontext->__ss.__pc,
            (unsigned long long)uc->uc_mcontext->__ss.__lr);
    void *frames[16];
    backtrace_symbols_fd(frames, backtrace(frames, 16), 2);
    _exit(3);
}

int main(int argc, char **argv)
{
    setvbuf(stdout, 0, _IONBF, 0);
    struct sigaction sa = {0};
    sa.sa_sigaction = fault;
    sa.sa_flags = SA_SIGINFO | SA_ONSTACK;
    sigaction(SIGBUS, &sa, 0);
    sigaction(SIGSEGV, &sa, 0);
    const char *extract = argc > 1 ? argv[1] : "extract/usa";
    char path[512];
    if (window_init() != 0)
        return 2;
    snprintf(path, sizeof path, "%s/arm9/arm9.bin", extract);
    if (window_load_file(MAIN_RAM, path, MAIN_RAM_SIZE) <= 0)
        return 2;
    snprintf(path, sizeof path, "%s/arm9/itcm.bin", extract);
    window_load_file(ITCM, path, ITCM_SIZE);
    snprintf(path, sizeof path, "%s/arm9/dtcm.bin", extract);
    window_load_file(DTCM, path, DTCM_SIZE);

    /* the game's C runs on a stack inside the window, so &local is a reference */
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstack(&attr, window_host(STACKS, STACKS_SIZE), STACKS_SIZE);
    pthread_t t;
    pthread_create(&t, &attr, run, 0);
    pthread_join(t, 0);
    printf(failures ? "%d FAILED\n" : "all passed\n", failures);
    return failures != 0;
}
