/* HAL test (port/hal/sdk_mi.c, sdk_mtx.c, sdk_misc.c, softfloat.c,
 * game_asm.c): each routine on the window against hand-computed results.
 * I/O accesses are recorded by this file's khdays_io_load/store; the game
 * functions game_asm.c calls are scripted stubs here.
 *   sh port/tests/hal_test.sh */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "context.h"
#include "events.h"
#include "io_math.h"
#include "hal.h"

/* ---- the routines under test, as the rewritten game declares them ---- */
u32 MI_CpuCopy8(khdays_ref, khdays_ref, u32);
u32 MI_CpuFill8(khdays_ref, u32, u32);
u32 MIi_CpuClear16(u32, khdays_ref, u32);
u32 MIi_CpuClear32(u32, khdays_ref, u32);
u32 MIi_CpuClearFast(u32, khdays_ref, u32);
u32 MIi_CpuCopy16(khdays_ref, khdays_ref, u32);
u32 MIi_CpuCopy32(khdays_ref, khdays_ref, u32);
u32 MIi_CpuCopyFast(khdays_ref, khdays_ref, u32);
u32 MI_Copy32B(khdays_ref, khdays_ref);
u32 MI_Copy36B(khdays_ref, khdays_ref);
u32 MI_Copy48B(khdays_ref, khdays_ref);
u32 MI_Copy64B(khdays_ref, khdays_ref);
u32 MI_SwapWord(u32, khdays_ref);
void CpuSet(khdays_ref, khdays_ref, u32);
u32 MI_UncompressLZ8(khdays_ref, khdays_ref);
u32 MI_UncompressRL8(khdays_ref, khdays_ref);
u32 MI_UncompressHuffman(khdays_ref, khdays_ref);
u32 MIi_UncompressBackward(khdays_ref);
u32 MTX_Copy33To44_(khdays_ref, khdays_ref);
u32 MTX_Copy44To43_(khdays_ref, khdays_ref);
u32 MTX_Identity22_(khdays_ref);
u32 MTX_Identity33_(khdays_ref);
u32 MTX_Identity43_(khdays_ref);
u32 MTX_Identity44_(khdays_ref);
u32 MTX_RotX44_(khdays_ref, u32, u32);
u32 MTX_RotY44_(khdays_ref, u32, u32);
u32 MTX_RotZ33_(khdays_ref, u32, u32);
u32 MTX_RotZ43_(khdays_ref, u32, u32);
u32 MTX_RotZ44_(khdays_ref, u32, u32);
u32 MTX_Scale22_(khdays_ref, u32, u32);
u32 MTX_Scale33_(khdays_ref, u32, u32, u32);
u32 MTX_Scale43_(khdays_ref, u32, u32, u32);
u32 MTX_Scale44_(khdays_ref, u32, u32, u32);
u32 DC_FlushAll(void);
u32 DC_FlushRange(khdays_ref, u32);
u32 DC_InvalidateAll(void);
u32 DC_InvalidateRange(khdays_ref, u32);
u32 DC_StoreAll(void);
u32 DC_StoreRange(khdays_ref, u32);
u32 DC_WaitWriteBufferEmpty(void);
u32 IC_InvalidateAll(void);
u32 IC_InvalidateRange(khdays_ref, u32);
u32 GX_SendFifo48B(khdays_ref);
u32 GX_SendFifo64B(khdays_ref);
u32 GXi_NopClearFifo128_(khdays_ref);
u32 OsCountZeroBits(u32);
u32 MATH_QSort(khdays_ref, u32, u32, khdays_ref, khdays_ref);
u32 OS_GetDTCMAddress(void);
u32 OS_GetProcMode(void);
u32 OS_SetProtectionRegion1(u32);
u32 OS_SetProtectionRegion2(u32);
u32 OS_SetDPermissionsForProtectionRegion(u32, u32);
u32 OS_UnlockCartridgeAlias(u32);
u32 RtcWaitBusy(void);
void ItemMenu_SortItemIds(khdays_ref, u32);
void Shop_BuildRecipeGroupList(khdays_ref);
void os_dump_threads(void);
u32 OS_SaveContext(khdays_ref);
void Task_InitializeResumeContext(khdays_ref);
int Task_SwitchResumeContext(khdays_ref, khdays_ref);
void Task_SaveContextAndYieldToScheduler(s32);
void Task_ReturnToSchedulerForRestart(void);
u32 _fadd(u32, u32);
u32 _fdiv(u32, u32);
u32 _fmul(u32, u32);
u32 _ffix(u32);
u32 _ffixu(u32);
u32 _fflt(u32);
u32 _ffltu(u32);
u32 _fsqrt(u32);
u32 _d2f(u64);
u64 _ddiv(u64, u64);
u64 _dmul(u64, u64);
u32 _dfix(u64);
u64 _dflt(u32);
u64 _dfltu(u32);
u64 _dsqrt(u64);
u64 _ll_ufrom_d(u64);
u64 _ll_udiv(u64, u64);
u64 _ull_mod(u64, u64);
u64 _s32_div_f(u32, u32);
u64 _u32_div_f(u32, u32);

static int failures, checks;
#define CHECK(cond, ...)                                                                                     \
    do {                                                                                                     \
        checks++;                                                                                            \
        if (!(cond)) {                                                                                       \
            failures++;                                                                                      \
            printf("FAIL: " __VA_ARGS__);                                                                    \
            printf("\n");                                                                                    \
        } else {                                                                                             \
            printf("ok:   " __VA_ARGS__);                                                                    \
            printf("\n");                                                                                    \
        }                                                                                                    \
    } while (0)
#define SECTION(name) printf("-- %s\n", name)

/* ---- the I/O model: a recorded access log over a register page ---- */
static u8 io_regs[0x1000];
static struct { u32 addr, size, value, store; } io_log[512];
static u32 io_n;
unsigned int khdays_io_load(khdays_ref a, unsigned int size)
{
    u32 v = 0;
    memcpy(&v, io_regs + (a & 0xfff), size);
    if (io_n < 512)
        io_log[io_n++] = (typeof(io_log[0])){a, size, v, 0};
    return v;
}
void khdays_io_store(khdays_ref a, unsigned int size, unsigned int v)
{
    memcpy(io_regs + (a & 0xfff), &v, size);
    if (io_n < 512)
        io_log[io_n++] = (typeof(io_log[0])){a, size, v, 1};
}

/* The fixture runs in system mode without an interrupt scheduler. */
unsigned int khdays_spin_count;
unsigned int cpu_cpsr_mask;

unsigned long long events_frame(void)
{
    return 0;
}

unsigned int io_math_load(khdays_ref address, unsigned int size)
{
    (void)address;
    (void)size;
    return 0;
}

int events_in_irq(void)
{
    return 0;
}

void khdays_spin_tick(void)
{
    khdays_spin_count = 0;
}

void events_spin(unsigned long long cycles)
{
    fprintf(stderr, "HAL fixture unexpectedly waited for %llu cycles\n", cycles);
    abort();
}

/* ---- memory helpers ---- */
#define BUF 0x02300000u /* scratch areas in main RAM */
#define BUF2 0x02310000u
static u8 *H(khdays_ref r) { return khdays_window + r; }
static void pattern(khdays_ref r, u32 n, u32 seed)
{
    for (u32 i = 0; i < n; i++)
        H(r)[i] = (u8)(seed + i * 37 + (i >> 3));
}
static u32 bits_f(float f) { return khdays_f2u(f); }
static u64 bits_d(double d) { return khdays_d2u(d); }

/* ---- function references the tests hand the HAL ---- */
#define CMP_U16_REF 0x02000100u   /* a test comparator: u16 keys ascending */
#define TASK_FIXTURE_REF 0x02000104u
enum TaskFixtureMode {
    TASK_FIXTURE_RETURN,
    TASK_FIXTURE_SUSPEND,
    TASK_FIXTURE_STOP,
    TASK_FIXTURE_STOP_NEGATIVE,
    TASK_FIXTURE_RESTART,
};
static unsigned int task_fixture_runs, task_fixture_resumes;
static u32 cmp_calls;
static s32 cmp_u16(khdays_ref a, khdays_ref b)
{
    cmp_calls++;
    return (s32)rd16(a) - (s32)rd16(b);
}
static s32 shop_cmp(khdays_ref a, khdays_ref b) /* Shop_CompareRecipeGroupsForDisplay stub */
{
    cmp_calls++;
    return (s32)rd16(a) - (s32)rd16(b);
}
static u32 task_fixture(khdays_ref context)
{
    task_fixture_runs++;
    switch (rd32(context + 8)) {
    case TASK_FIXTURE_SUSPEND:
        Task_SaveContextAndYieldToScheduler(2);
        task_fixture_resumes++;
        break;
    case TASK_FIXTURE_STOP:
        Task_SaveContextAndYieldToScheduler(0);
        abort();
    case TASK_FIXTURE_STOP_NEGATIVE:
        Task_SaveContextAndYieldToScheduler(-1);
        abort();
    case TASK_FIXTURE_RESTART:
        wr32(context + 8, TASK_FIXTURE_RETURN);
        Task_InitializeResumeContext(context);
        Task_ReturnToSchedulerForRestart();
        abort();
    }
    return 0;
}

khdays_function_pointer khdays_function(khdays_ref r)
{
    if (r == CMP_U16_REF || r == 0x0210ac5cu)
        return (khdays_function_pointer)cmp_u16;
    if (r == 0x02134284u)
        return (khdays_function_pointer)shop_cmp;
    if (r == TASK_FIXTURE_REF)
        return (khdays_function_pointer)task_fixture;
    fprintf(stderr, "khdays_function: no function 0x%08x\n", r);
    abort();
}

/* ---- game function stubs for game_asm.c ---- */
static u32 unlock_arg;
s32 OS_UnlockCartridge(u32 id)
{
    unlock_arg = id;
    return 0x55;
}
#define WORK 0x0233c000u
static u32 alloc_heap, alloc_size, freed;
khdays_ref Mem_AllocSigned(s32 heap, s32 size)
{
    alloc_heap = (u32)heap;
    alloc_size = (u32)size;
    return WORK;
}
void Mem_FreeThunk(khdays_ref p) { freed = p; }

#define SHOP 0x02320000u
#define GROUPWIN 0x0233e000u
#define LIST 0x0233e100u
#define ENTRY 0x02330000u
static u32 st_state, st_visible;
static khdays_ref st_group[0x6a], st_recipe[0x400];
static u32 grid_args[4], scroll_args[4], help_arg;
u32 EventScript_GetSavedEventState(void) { return st_state; }
khdays_ref Inventory_FindEntry(u32 id) { return id == 0x1b0 ? ENTRY : 0; }
khdays_ref Shop_GetRecipeGroupData(s32 g) { return st_group[g]; }
khdays_ref ItemRecipe_GetData(s32 id) { return st_recipe[id & 0x3ff]; }
u32 SaveData_GetFlag(u32 f) { return f != 4; }
u32 ItemMenu_GetItemListingFlag(u32 id) { return id == 14; }
void UiList_ConfigureGrid(khdays_ref l, s32 c, s32 n, s32 s)
{
    grid_args[0] = l, grid_args[1] = (u32)c, grid_args[2] = (u32)n, grid_args[3] = (u32)s;
}
u32 UiList_GetVisibleRowCount(khdays_ref l)
{
    (void)l;
    return st_visible;
}
void UiList_SetScrollAndSelection(khdays_ref l, s32 a, s32 b, s32 c)
{
    scroll_args[0] = l, scroll_args[1] = (u32)a, scroll_args[2] = (u32)b, scroll_args[3] = (u32)c;
}
void Shop_RequestRecipeGroupHelpRefresh(khdays_ref x) { help_arg = x; }

/* ---------------------------------------------------------------- */

static void test_copy_fill(void)
{
    SECTION("MI_CpuCopy8 / MI_CpuFill8: every alignment pair, sizes 0-9, 33");
    static const u32 sizes[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 33};
    int ok_copy = 1, ok_fill = 1;
    for (u32 so = 0; so < 4; so++)
        for (u32 d0 = 0; d0 < 4; d0++)
            for (u32 k = 0; k < sizeof sizes / sizeof sizes[0]; k++) {
                u32 n = sizes[k];
                u8 want[64];
                pattern(BUF, 64, 1);
                pattern(BUF2, 64, 100);
                memcpy(want, H(BUF2), 64);
                memcpy(want + 8 + d0, H(BUF + so), n);
                MI_CpuCopy8(BUF + so, BUF2 + 8 + d0, n);
                if (memcmp(want, H(BUF2), 64))
                    ok_copy = 0, printf("  copy so=%u do=%u n=%u differs\n", so, d0, n);
                pattern(BUF2, 64, 100);
                memcpy(want, H(BUF2), 64);
                memset(want + 8 + d0, 0xa5, n);
                MI_CpuFill8(BUF2 + 8 + d0, 0xa5, n);
                if (memcmp(want, H(BUF2), 64))
                    ok_fill = 0, printf("  fill do=%u n=%u differs\n", d0, n);
            }
    CHECK(ok_copy, "MI_CpuCopy8 matches memcpy and leaves its neighbours");
    CHECK(ok_fill, "MI_CpuFill8 matches memset and leaves its neighbours");
    /* r0 on exit: n == 0 -> src; a word-co-aligned copy ending odd -> the
     * merged last halfword; a mixed-parity copy -> the aligned source after
     * the last halfword read */
    pattern(BUF, 16, 1);
    pattern(BUF2, 16, 100);
    CHECK(MI_CpuCopy8(BUF + 1, BUF2, 0) == BUF + 1, "MI_CpuCopy8 n=0 returns src");
    u32 r = MI_CpuCopy8(BUF, BUF2, 5);
    CHECK(r == ((u32)H(BUF2)[5] << 8 | H(BUF)[4]), "MI_CpuCopy8 odd tail returns the merged halfword (%x)", r);
    CHECK(MI_CpuCopy8(BUF + 1, BUF2, 4) == BUF + 6, "MI_CpuCopy8 mixed parity returns the source read end");
    CHECK(MI_CpuFill8(BUF2 + 1, 0, 6) == BUF2 + 6, "MI_CpuFill8 returns the last halfword address");
    /* bits above the low byte leak into the doubled pattern as on the DS */
    MI_CpuFill8(BUF2, 0x112, 4);
    CHECK(rd32(BUF2) == 0x13131312u, "MI_CpuFill8 value 0x112 fills 12 13 13 13 (%08x)", rd32(BUF2));
}

static void test_clear_copy_fixed(void)
{
    SECTION("MIi_CpuClear*/Copy*, MI_CopyNNB, MI_SwapWord, CpuSet");
    pattern(BUF2, 0x60, 7);
    CHECK(MIi_CpuClear16(0xbeef, BUF2, 6) == 0xbeef && rd16(BUF2) == 0xbeef && rd16(BUF2 + 4) == 0xbeef &&
              rd16(BUF2 + 6) != 0xbeef,
          "MIi_CpuClear16 6 bytes");
    pattern(BUF2, 0x60, 7);
    MIi_CpuClear32(0x11223344, BUF2, 12);
    CHECK(rd32(BUF2) == 0x11223344 && rd32(BUF2 + 8) == 0x11223344 && rd32(BUF2 + 12) != 0x11223344,
          "MIi_CpuClear32 12 bytes");
    pattern(BUF2, 0x60, 7);
    MIi_CpuClearFast(0xcafef00d, BUF2, 0x44); /* two 32-byte blocks and one word */
    int ok = 1;
    for (u32 i = 0; i < 0x44; i += 4)
        ok &= rd32(BUF2 + i) == 0xcafef00d;
    CHECK(ok && rd32(BUF2 + 0x44) != 0xcafef00d, "MIi_CpuClearFast 0x44 bytes");
    pattern(BUF, 0x60, 3);
    pattern(BUF2, 0x60, 9);
    CHECK(MIi_CpuCopy16(BUF, BUF2, 10) == BUF && !memcmp(H(BUF), H(BUF2), 10) && H(BUF2)[10] != H(BUF)[10],
          "MIi_CpuCopy16 10 bytes returns src");
    pattern(BUF2, 0x60, 9);
    CHECK(MIi_CpuCopy32(BUF, BUF2, 20) == BUF + 20 && !memcmp(H(BUF), H(BUF2), 20) && H(BUF2)[20] != H(BUF)[20],
          "MIi_CpuCopy32 20 bytes returns src + 20");
    pattern(BUF2, 0x60, 9);
    CHECK(MIi_CpuCopyFast(BUF, BUF2, 0x48) == BUF + 0x48 && !memcmp(H(BUF), H(BUF2), 0x48) &&
              H(BUF2)[0x48] != H(BUF)[0x48],
          "MIi_CpuCopyFast 0x48 bytes returns src + 0x48");
    static const struct { u32 (*f)(khdays_ref, khdays_ref); u32 n; const char *name; } fixed[] = {
        {MI_Copy32B, 32, "MI_Copy32B"}, {MI_Copy36B, 36, "MI_Copy36B"}, {MI_Copy48B, 48, "MI_Copy48B"},
        {MI_Copy64B, 64, "MI_Copy64B"}};
    for (u32 k = 0; k < 4; k++) {
        pattern(BUF2, 0x60, 9);
        u32 r = fixed[k].f(BUF, BUF2);
        u32 want = k == 3 ? rd32(BUF + 48) : BUF + fixed[k].n; /* Copy64B: ldmia r0, {r0, ...} */
        CHECK(!memcmp(H(BUF), H(BUF2), fixed[k].n) && H(BUF2)[fixed[k].n] != H(BUF)[fixed[k].n] && r == want,
              "%s copies %u bytes, returns %08x", fixed[k].name, fixed[k].n, want);
    }
    wr32(BUF2, 0x12345678);
    CHECK(MI_SwapWord(0xabcdef01, BUF2) == 0x12345678 && rd32(BUF2) == 0xabcdef01, "MI_SwapWord");
    /* CTRDGi_InitCommon's call: one 32-bit word filled from a zero source */
    wr32(BUF, 0);
    pattern(BUF2, 16, 9);
    CpuSet(BUF, BUF2, 0x05000001);
    CHECK(rd32(BUF2) == 0 && rd32(BUF2 + 4) != 0, "CpuSet 0x05000001: one word filled");
    pattern(BUF, 16, 3);
    pattern(BUF2, 16, 9);
    CpuSet(BUF, BUF2, 3); /* three halfwords copied */
    CHECK(!memcmp(H(BUF), H(BUF2), 6) && rd16(BUF2 + 6) != rd16(BUF + 6), "CpuSet 16-bit copy of 3");
}

static void test_io(void)
{
    SECTION("I/O destinations: access order and widths");
    io_n = 0;
    MIi_CpuClear32(0, 0x04000330, 0x10);
    int ok = io_n == 4;
    for (u32 i = 0; i < io_n; i++)
        ok &= io_log[i].store && io_log[i].addr == 0x04000330 + 4 * i && io_log[i].size == 4;
    CHECK(ok, "MIi_CpuClear32(0, 0x04000330, 0x10): 4 word stores in order");
    io_n = 0;
    pattern(BUF, 0x40, 5);
    MIi_CpuCopy16(BUF, 0x04000380, 8);
    ok = io_n == 4;
    for (u32 i = 0; i < io_n; i++)
        ok &= io_log[i].store && io_log[i].addr == 0x04000380 + 2 * i && io_log[i].size == 2 &&
              io_log[i].value == rd16(BUF + 2 * i);
    CHECK(ok, "MIi_CpuCopy16 to 0x04000380: halfword stores");
    io_n = 0;
    for (u32 i = 0; i < 64; i++)
        io_regs[0x640 + i] = (u8)i;
    pattern(BUF2, 0x48, 9);
    MI_Copy64B(0x04000640, BUF2);
    ok = io_n == 16 && !memcmp(H(BUF2), io_regs + 0x640, 64);
    for (u32 i = 0; i < io_n; i++)
        ok &= !io_log[i].store && io_log[i].addr == 0x04000640 + 4 * i;
    CHECK(ok, "MI_Copy64B from 0x04000640: 16 word loads");
    pattern(BUF, 0x40, 5);
    io_n = 0;
    CHECK(GX_SendFifo48B(BUF) == BUF + 48, "GX_SendFifo48B returns src + 48");
    ok = io_n == 12;
    for (u32 i = 0; i < io_n; i++)
        ok &= io_log[i].store && io_log[i].addr == 0x04000400 + 4 * (i % 3) && io_log[i].value == rd32(BUF + 4 * i);
    CHECK(ok, "GX_SendFifo48B: 4 x 3 words to 0x04000400/404/408 (stmia without write-back)");
    io_n = 0;
    GX_SendFifo64B(BUF);
    ok = io_n == 16;
    for (u32 i = 0; i < io_n; i++)
        ok &= io_log[i].store && io_log[i].addr == 0x04000400 + 4 * (i % 8) && io_log[i].value == rd32(BUF + 4 * i);
    CHECK(ok, "GX_SendFifo64B: 2 x 8 words to 0x04000400..0x0400041c");
    io_n = 0;
    GXi_NopClearFifo128_(0x04000400);
    ok = io_n == 128;
    for (u32 i = 0; i < io_n; i++)
        ok &= io_log[i].store && io_log[i].addr == 0x04000400 + 4 * (i % 4) && io_log[i].value == 0;
    CHECK(ok, "GXi_NopClearFifo128_: 32 x 4 zero words");
}

static void put_bytes(khdays_ref r, const u8 *b, u32 n) { memcpy(H(r), b, n); }

static void test_decompress(void)
{
    SECTION("LZ8 / RL8 / Huffman / backward on hand-made streams");
    /* LZ8 "ABCABCABCX": 3 literals, a pair (length 6, displacement 3), a literal */
    static const u8 lz[] = {0x10, 0x0a, 0x00, 0x00, 0x10, 'A', 'B', 'C', 0x30, 0x02, 'X'};
    put_bytes(BUF, lz, sizeof lz);
    memset(H(BUF2), 0xee, 16);
    u32 r = MI_UncompressLZ8(BUF, BUF2);
    CHECK(!memcmp(H(BUF2), "ABCABCABCX", 10) && H(BUF2)[10] == 0xee && r == BUF + 11, "MI_UncompressLZ8");
    /* RL8 "AAAAABCD": a run of 5, 3 literals */
    static const u8 rl[] = {0x30, 0x08, 0x00, 0x00, 0x82, 'A', 0x02, 'B', 'C', 'D'};
    put_bytes(BUF, rl, sizeof rl);
    memset(H(BUF2), 0xee, 16);
    r = MI_UncompressRL8(BUF, BUF2);
    CHECK(!memcmp(H(BUF2), "AAAAABCD", 8) && H(BUF2)[8] == 0xee && r == BUF + 10, "MI_UncompressRL8");
    /* Huffman, 8-bit symbols: a = 0, b = 10, c = 11; "abcacbba" =
     * 0 10 11 0 11 10 10 0 = 0x5ba00000 MSB first. Tree (size byte 3,
     * bitstream at +12): root 0x80 (left data, children at +6), 'a', node
     * 0xc0 (both data, children at +8), 'b', 'c', padding */
    static const u8 hf[] = {0x28, 0x08, 0x00, 0x00, 0x03, 0x80, 'a', 0xc0, 'b', 'c', 0, 0, 0x00, 0x00, 0xa0, 0x5b};
    put_bytes(BUF, hf, sizeof hf);
    memset(H(BUF2), 0xee, 16);
    r = MI_UncompressHuffman(BUF, BUF2);
    CHECK(!memcmp(H(BUF2), "abcacbba", 8) && H(BUF2)[8] == 0xee && r == BUF + 16, "MI_UncompressHuffman 8-bit");
    /* backward (crt0's): "XYZXYZ" from literals Z Y X and a pair (hi 0, lo
     * 0: length 3, displacement 2), read downward from end - 8; footer
     * header length 8, compressed length 14, growth 8 */
    khdays_ref end = BUF + 0x40;
    static const u8 bk[] = {0x00, 0x00, 'X', 'Y', 'Z', 0x10};
    memset(H(BUF), 0xee, 0x60);
    put_bytes(end - 14, bk, sizeof bk);
    wr32(end - 8, 8u << 24 | 14);
    wr32(end - 4, 8);
    r = MIi_UncompressBackward(end);
    CHECK(!memcmp(H(end + 2), "XYZXYZ", 6) && H(end)[1] == 0xee && r == 0, "MIi_UncompressBackward");
    CHECK(MIi_UncompressBackward(0) == 0, "MIi_UncompressBackward(0) returns");
}

static int mtx_is(khdays_ref m, const s32 *want, u32 n)
{
    for (u32 i = 0; i < n; i++)
        if ((s32)rd32(m + 4 * i) != want[i]) {
            printf("  m[%u] = %d, want %d\n", i, (s32)rd32(m + 4 * i), want[i]);
            return 0;
        }
    return 1;
}

static void test_mtx(void)
{
    SECTION("MTX: identity, scale, rotation (sin 30 = 0x800, cos 30 = 0xddb), copies");
    const s32 S = 0x800, C = 0xddb, O = 0x1000;
    khdays_ref m = BUF2;
    memset(H(m), 0xcc, 0x80);
    CHECK(MTX_Identity22_(m) == m + 0x10 && mtx_is(m, (s32[]){O, 0, 0, O}, 4), "MTX_Identity22_");
    CHECK(MTX_Identity33_(m) == m + 0x20 && mtx_is(m, (s32[]){O, 0, 0, 0, O, 0, 0, 0, O}, 9), "MTX_Identity33_");
    CHECK(MTX_Identity43_(m) == m + 0x30 && mtx_is(m, (s32[]){O, 0, 0, 0, O, 0, 0, 0, O, 0, 0, 0}, 12),
          "MTX_Identity43_");
    CHECK(MTX_Identity44_(m) == m + 0x40 && mtx_is(m, (s32[]){O, 0, 0, 0, 0, O, 0, 0, 0, 0, O, 0, 0, 0, 0, O}, 16),
          "MTX_Identity44_");
    memset(H(m), 0xcc, 0x80);
    CHECK(MTX_RotX44_(m, S, C) == m + 0x3c &&
              mtx_is(m, (s32[]){O, 0, 0, 0, 0, C, S, 0, 0, -S, C, 0, 0, 0, 0, O}, 16),
          "MTX_RotX44_");
    memset(H(m), 0xcc, 0x80);
    CHECK(MTX_RotY44_(m, S, C) == m + 0x40 &&
              mtx_is(m, (s32[]){C, 0, -S, 0, 0, O, 0, 0, S, 0, C, 0, 0, 0, 0, O}, 16),
          "MTX_RotY44_");
    memset(H(m), 0xcc, 0x80);
    CHECK(MTX_RotZ33_(m, S, C) == m + 0x14 && mtx_is(m, (s32[]){C, S, 0, -S, C, 0, 0, 0, O}, 9), "MTX_RotZ33_");
    memset(H(m), 0xcc, 0x80);
    CHECK(MTX_RotZ43_(m, S, C) == m + 0x30 && mtx_is(m, (s32[]){C, S, 0, -S, C, 0, 0, 0, O, 0, 0, 0}, 12),
          "MTX_RotZ43_");
    memset(H(m), 0xcc, 0x80);
    CHECK(MTX_RotZ44_(m, S, C) == m + 0x40 &&
              mtx_is(m, (s32[]){C, S, 0, 0, -S, C, 0, 0, 0, 0, O, 0, 0, 0, 0, O}, 16),
          "MTX_RotZ44_");
    memset(H(m), 0xcc, 0x80);
    CHECK(MTX_Scale22_(m, 2, 3) == m + 0x0c && mtx_is(m, (s32[]){2, 0, 0, 3}, 4) && rd32(m + 16) == 0xcccccccc,
          "MTX_Scale22_");
    CHECK(MTX_Scale33_(m, 2, 3, 4) == m + 0x20 && mtx_is(m, (s32[]){2, 0, 0, 0, 3, 0, 0, 0, 4}, 9), "MTX_Scale33_");
    CHECK(MTX_Scale43_(m, 2, 3, 4) == m + 0x30 && mtx_is(m, (s32[]){2, 0, 0, 0, 3, 0, 0, 0, 4, 0, 0, 0}, 12),
          "MTX_Scale43_");
    CHECK(MTX_Scale44_(m, 2, 3, 4) == m + 0x3c &&
              mtx_is(m, (s32[]){2, 0, 0, 0, 0, 3, 0, 0, 0, 0, 4, 0, 0, 0, 0, O}, 16),
          "MTX_Scale44_");
    for (u32 i = 0; i < 16; i++)
        wr32(BUF + 4 * i, 100 + i);
    memset(H(m), 0xcc, 0x80);
    CHECK(MTX_Copy44To43_(BUF, m) == BUF + 0x40 &&
              mtx_is(m, (s32[]){100, 101, 102, 104, 105, 106, 108, 109, 110, 112, 113, 114}, 12),
          "MTX_Copy44To43_");
    CHECK(MTX_Copy33To44_(BUF, m) == BUF + 0x24 &&
              mtx_is(m, (s32[]){100, 101, 102, 0, 103, 104, 105, 0, 106, 107, 108, 0, 0, 0, 0, O}, 16),
          "MTX_Copy33To44_");
}

static void test_misc(void)
{
    SECTION("cache no-ops, CPU state, clz, cartridge, RTC");
    CHECK(DC_FlushAll() == 0x400 && DC_StoreAll() == 0x400 && DC_InvalidateAll() == 0 &&
              DC_WaitWriteBufferEmpty() == 0 && IC_InvalidateAll() == 0,
          "cache *All return the asm's r0");
    CHECK(DC_FlushRange(0x02000010, 0x30) == 0x02000040 && DC_StoreRange(0x02000000, 1) == 0x02000020 &&
              DC_InvalidateRange(0x0200001f, 0x21) == 0x02000040 && IC_InvalidateRange(0x02000000, 0) == 0x02000020,
          "cache *Range return the line after the last");
    CHECK(OsCountZeroBits(0) == 32 && OsCountZeroBits(1) == 31 && OsCountZeroBits(0x80000000) == 0 &&
              OsCountZeroBits(0x00010000) == 15,
          "OsCountZeroBits");
    CHECK(OS_GetDTCMAddress() == 0x027e0000 && OS_GetProcMode() == 0x1f, "OS_GetDTCMAddress / OS_GetProcMode");
    CHECK(OS_SetProtectionRegion1(0x1234) == 0x1234 && OS_SetProtectionRegion2(7) == 7 &&
              OS_SetDPermissionsForProtectionRegion(0xf0, 0x30) == 0xf0,
          "protection setters keep r0");
    CHECK(OS_UnlockCartridgeAlias(9) == 0x55 && unlock_arg == 9, "OS_UnlockCartridgeAlias calls OS_UnlockCartridge");
    wr32(0x02120a78, 5);
    CHECK(RtcWaitBusy() == 5, "RtcWaitBusy returns the lock word");
}

static void test_qsort(void)
{
    SECTION("MATH_QSort");
    static const u16 keys[] = {5, 3, 9, 1, 3, 8, 2, 7, 3, 0};
    static const u16 sorted[] = {0, 1, 2, 3, 3, 3, 5, 7, 8, 9};
    static const u32 widths[] = {2, 4, 6, 8};
    for (u32 w = 0; w < 4; w++)
        for (int work = 0; work < 2; work++) {
            u32 width = widths[w];
            pattern(BUF, 0x100, 11);
            for (u32 i = 0; i < 10; i++)
                wr16(BUF + i * width, keys[i]);
            /* each element carries its key's copy in its last halfword so a
             * swap that drops bytes is visible */
            if (width >= 4)
                for (u32 i = 0; i < 10; i++)
                    wr16(BUF + i * width + width - 2, keys[i] ^ 0xffff);
            u32 r = MATH_QSort(BUF, 10, width, CMP_U16_REF, work ? BUF2 : 0);
            int ok = 1;
            for (u32 i = 0; i < 10; i++) {
                ok &= rd16(BUF + i * width) == sorted[i];
                if (width >= 4)
                    ok &= rd16(BUF + i * width + width - 2) == (sorted[i] ^ 0xffff);
            }
            /* with no work buffer r0 is the stack frame + 4: (32 - clz(10)) * 8 + 4 */
            CHECK(ok && (work || r == 4 * 8 + 4), "MATH_QSort width %u, %s work buffer (r0 %x)", width,
                  work ? "a" : "no", r);
        }
    cmp_calls = 0;
    CHECK(MATH_QSort(BUF, 1, 2, CMP_U16_REF, 0) == BUF && cmp_calls == 0, "MATH_QSort n=1 returns base, no compares");
}

static void test_softfloat(void)
{
    SECTION("soft-float: host IEEE bit patterns, truncation, the helpers' special cases");
    const u32 fnan = 0x7fffffffu;
    CHECK(_fadd(bits_f(1.5f), bits_f(-2.25f)) == bits_f(-0.75f), "_fadd 1.5 + -2.25");
    CHECK(_fadd(bits_f(1e30f), bits_f(1.0f)) == bits_f(1e30f), "_fadd absorption");
    CHECK(_fadd(0x7f800000, 0xff800000) == fnan, "_fadd inf + -inf = 0x7fffffff");
    CHECK(_fmul(bits_f(-3.0f), bits_f(0.5f)) == bits_f(-1.5f), "_fmul -3 * 0.5");
    CHECK(_fmul(bits_f(1e-30f), bits_f(1e-10f)) == bits_f(1e-30f * 1e-10f) && (bits_f(1e-30f * 1e-10f) >> 23) == 0,
          "_fmul to a denormal");
    CHECK(_fdiv(bits_f(1.0f), bits_f(3.0f)) == bits_f(1.0f / 3.0f), "_fdiv 1/3");
    CHECK(_fdiv(bits_f(-1.0f), 0) == 0xff800000 && _fdiv(0, 0) == fnan, "_fdiv x/0 = inf, 0/0 = 0x7fffffff");
    CHECK(_fsqrt(bits_f(2.0f)) == 0x3fb504f3 && _fsqrt(0x80000000) == 0x80000000, "_fsqrt 2, -0");
    wr32(0x02121990, 0);
    CHECK(_fsqrt(bits_f(-4.0f)) == 0xffc00000 && rd32(0x02121990) == 0x21, "_fsqrt -4 = 0xffc00000, errno EDOM");
    CHECK(_ffix(bits_f(-2.7f)) == (u32)-2 && _ffix(bits_f(2.9999f)) == 2 && _ffix(bits_f(0.5f)) == 0,
          "_ffix truncates");
    CHECK(_ffix(bits_f(3e9f)) == 0x7fffffff && _ffix(bits_f(-3e9f)) == 0x80000000 && _ffix(0x7fc00000) == 0x7fffffff &&
              _ffix(bits_f(-2147483648.0f)) == 0x80000000,
          "_ffix saturates");
    CHECK(_ffixu(bits_f(-1.0f)) == 0 && _ffixu(bits_f(5e9f)) == 0xffffffff && _ffixu(bits_f(4294967040.0f)) == 0xffffff00 &&
              _ffixu(0xffc00000) == 0xffffffff,
          "_ffixu: negative 0, large and negative NaN all ones");
    CHECK(_fflt((u32)-7) == bits_f(-7.0f) && _fflt(0x7fffffff) == 0x4f000000 && _fflt(16777217) == 0x4b800000 &&
              _fflt(16777219) == 0x4b800002 && _fflt(0) == 0 && _fflt(0x80000000) == 0xcf000000,
          "_fflt rounds to nearest even");
    CHECK(_ffltu(0xffffffff) == 0x4f800000 && _ffltu(3) == bits_f(3.0f), "_ffltu");
    CHECK(_d2f(bits_d(1.0 / 3.0)) == bits_f((float)(1.0 / 3.0)) && _d2f(bits_d(-1e300)) == 0xff800000 &&
              _d2f(1) == 0 && _d2f(0x8000000000000001ull) == 0x80000000 && _d2f(0x7ff8000000000000ull) == fnan &&
              _d2f(bits_d(1e-40)) == bits_f((float)1e-40),
          "_d2f: rounding, overflow, denormal input to 0, NaN, denormal output");
    CHECK(_dmul(bits_d(1.5), bits_d(-4.0)) == bits_d(-6.0) && _dmul(bits_d(0.1), bits_d(0.1)) == bits_d(0.1 * 0.1),
          "_dmul");
    CHECK(_dmul(0x7ff0000000000000ull, 0) == 0x7fffffffffffffffull, "_dmul inf * 0 = 0x7fffffffffffffff");
    CHECK(_ddiv(bits_d(1.0), bits_d(3.0)) == bits_d(1.0 / 3.0) && _ddiv(bits_d(-1.0), 0) == 0xfff0000000000000ull &&
              _ddiv(0, 0) == 0x7ff8000000000000ull && _ddiv(1ull << 63, 0) == 0xfff8000000000000ull,
          "_ddiv: 1/3, -1/0, 0/0 and -0/0 (NaN with the dividend's sign)");
    CHECK(_dfix(bits_d(-2.9)) == (u32)-2 && _dfix(bits_d(3e9)) == 0x7fffffff && _dfix(bits_d(-3e9)) == 0x80000000 &&
              _dfix(bits_d(0.999)) == 0,
          "_dfix");
    CHECK(_dflt((u32)-5) == bits_d(-5.0) && _dflt(0) == 0 && _dfltu(0xffffffff) == bits_d(4294967295.0), "_dflt/_dfltu");
    CHECK(_dsqrt(bits_d(2.0)) == bits_d(sqrt(2.0)), "_dsqrt 2");
    wr32(0x02121990, 0);
    CHECK(_dsqrt(bits_d(-4.0)) == 0xfff8000000000000ull && rd32(0x02121990) == 0x21, "_dsqrt -4, errno EDOM");
    CHECK(_ll_ufrom_d(bits_d(123.9)) == 123 && _ll_ufrom_d(bits_d(-1.0)) == 0 &&
              _ll_ufrom_d(bits_d(18446744073709551616.0)) == ~0ull &&
              _ll_ufrom_d(bits_d(9223372036854775808.0)) == 1ull << 63 && _ll_ufrom_d(bits_d(4294967296.5)) == 1ull << 32,
          "_ll_ufrom_d");
    CHECK(_ll_udiv(100, 7) == 14 && _ll_udiv(0xffffffffffffffffull, 0x100000000ull) == 0xffffffff &&
              _ll_udiv(12345, 0) == 12345,
          "_ll_udiv (x / 0 = x)");
    CHECK(_ull_mod(100, 7) == 2 && _ull_mod(0xffffffffffffffffull, 0x100000000ull) == 0xffffffff &&
              _ull_mod(12345, 0) == 12345,
          "_ull_mod (x %% 0 = x)");
    CHECK((u32)_s32_div_f((u32)-7, 2) == (u32)-3 && (u32)_s32_div_f(7, (u32)-2) == (u32)-3 &&
              (u32)_s32_div_f((u32)-7, 0) == (u32)-7 && (u32)_s32_div_f(0x80000000, 0xffffffff) == 0x80000000,
          "_s32_div_f quotient (x / 0 = x, INT_MIN / -1 = INT_MIN)");
    CHECK(_s32_div_f((u32)-7, 2) >> 32 == (u32)-1 && _s32_div_f(7, (u32)-2) >> 32 == 1 &&
              _s32_div_f((u32)-7, 0) >> 32 == 0,
          "_s32_div_f remainder in the high word (r1), the dividend's sign");
    CHECK(_u32_div_f(7, 0) == 7 && (u32)_u32_div_f(0xffffffff, 3) == 0x55555555 && _u32_div_f(1234, 10) == (4ull << 32 | 123),
          "_u32_div_f quotient | remainder << 32 (x / 0 = x)");
}

/* ---- game_asm.c ---- */

static khdays_ref group_data(u32 g, u32 needState, u32 flag, u32 item0)
{
    khdays_ref d = 0x02334000 + g * 0x30;
    memset(H(d), 0, 0x30);
    wr16(d, (u16)needState);
    wr16(d + 2, (u16)flag);
    wr16(d + 4, (u16)item0);
    return d;
}
static khdays_ref recipe(u32 id, u32 a, u32 b, u32 c)
{
    khdays_ref r = 0x02336000 + id * 8;
    wr16(r, (u16)a);
    wr16(r + 2, (u16)b);
    wr16(r + 4, (u16)c);
    return r;
}

static void shop_world(u32 keep, u32 reselect)
{
    memset(H(SHOP), 0xcd, 0x1900);
    wr32(0x02139b40, SHOP); /* gShop */
    wr16(SHOP + 0x18bc, (u16)keep);
    wr16(SHOP + 0x1718, (u16)reselect);
    memset(st_group, 0, sizeof st_group);
    memset(st_recipe, 0, sizeof st_recipe);
    wr8(ENTRY + 3, 2); /* item 0x1b0 held */
    st_state = 5;
    st_visible = 1;
    /* group 0: item 10, recipe 0x1b0 (held) + 0x1b1 (not): kept, status 1 */
    st_group[0] = group_data(0, 0, 0, 10);
    st_recipe[10] = recipe(10, 0x1b0, 0x1b1, 0);
    /* group 1: needs event state 9 > 5: skipped */
    st_group[1] = group_data(1, 9, 0, 10);
    /* group 2: flag 4 clear: skipped */
    st_group[2] = group_data(2, 0, 4, 10);
    /* group 3: item 14, recipe 0x1b0 only (status 2), listing flag set
     * (status 3): every status 0 or 3, so the record is removed again */
    st_group[3] = group_data(3, 0, 0, 14);
    st_recipe[14] = recipe(14, 0x1b0, 0, 0);
    wr32(GROUPWIN + 0x88, LIST);
    wr32(GROUPWIN + 0x80, 0x0233e200);
    wr16(LIST + 0x9e, 0xffff); /* columns -1: sign-extended */
}

static void test_game_asm(void)
{
    SECTION("game asm: Shop_BuildRecipeGroupList, ItemMenu_SortItemIds");
    /* 1: groups 1/2 skipped by state and flag, group 3 made then removed */
    shop_world(0x50, 0);
    Shop_BuildRecipeGroupList(GROUPWIN);
    khdays_ref rec = SHOP + 0x334;
    int zero1 = 1;
    for (u32 i = 0; i < 0x30; i++)
        zero1 &= H(rec + 0x30)[i] == 0;
    CHECK(rd8(SHOP + 0x1714) == 1 && rd16(rec) == 0 && rd32(rec + 4) == st_group[0] && rd32(rec + 8) == 1 &&
              rd32(rec + 12) == 0 && zero1,
          "shop 1: one record (group 0, status 1); group 3's removed record cleared");
    CHECK(rd32(SHOP + 4 + (0x1b0 - 0x1af) * 4) == ENTRY && rd32(SHOP + 4) == 0, "shop 1: inventory entries cached");
    CHECK(alloc_heap == 5 && alloc_size == 4 && freed == WORK, "shop 1: work buffer 4 bytes from heap 5, freed");
    CHECK(grid_args[0] == LIST && grid_args[1] == 0xffffffff && grid_args[2] == 1 && grid_args[3] == 0,
          "shop 1: UiList_ConfigureGrid(list, -1, 1, 0)");
    CHECK(rd8(SHOP + 0x1715) == 0 && rd8(SHOP + 0x1716) == 0 && scroll_args[1] == 0 && scroll_args[2] == 0 &&
              help_arg == 0x0233e200 && rd16(SHOP + 0x18bc) == 0x50,
          "shop 1: no reselect: selection and scroll 0; help refreshed");
    /* 2: group 3 is the kept group: not removed; group 4 (as group 0)
     * added; reselect group 4 found after the sort, scroll clamped */
    shop_world(3, 4);
    st_group[4] = group_data(4, 0, 0, 10);
    st_visible = 1;
    cmp_calls = 0;
    Shop_BuildRecipeGroupList(GROUPWIN);
    CHECK(rd8(SHOP + 0x1714) == 3 && rd16(rec) == 0 && rd16(rec + 0x30) == 3 && rd16(rec + 0x60) == 4 &&
              rd32(rec + 0x30 + 8) == 3 && alloc_size == 16 && cmp_calls > 0,
          "shop 2: kept group 3 stays (status 3); 3 records sorted; 16-byte work buffer");
    CHECK(rd8(SHOP + 0x1715) == 2 && rd8(SHOP + 0x1716) == 2 && scroll_args[1] == 2 && scroll_args[2] == 2,
          "shop 2: reselect found at 2; scroll 0xcd clamped to count - visible = 2");
    /* 3: a kept record clears a matching kept group; a reselect not found
     * resets selection, scroll and reselect */
    shop_world(0, 0x60);
    st_group[0] = group_data(0, 0, 0, 10);
    wr16(SHOP + 0x18bc, 0);
    Shop_BuildRecipeGroupList(GROUPWIN);
    CHECK(rd8(SHOP + 0x1714) == 1 && rd16(SHOP + 0x1718) == 0 && rd8(SHOP + 0x1715) == 0 && rd8(SHOP + 0x1716) == 0,
          "shop 3: reselect 0x60 not found: selection, scroll, reselect 0");
    shop_world(0, 0);
    wr16(SHOP + 0x18bc, 0); /* group 0 kept with 0x18bc = 0: matches and is cleared (stays 0) */
    st_group[5] = group_data(5, 0, 0, 10);
    wr16(SHOP + 0x18bc, 5);
    Shop_BuildRecipeGroupList(GROUPWIN);
    CHECK(rd16(SHOP + 0x18bc) == 0 && rd8(SHOP + 0x1714) == 2, "shop 4: kept record clears a matching 0x18bc");

    /* ItemMenu_SortItemIds: 3 ids, 16-byte work buffer (8 * (log2 3 + 1)) */
    wr16(BUF, 30);
    wr16(BUF + 2, 10);
    wr16(BUF + 4, 20);
    alloc_size = 0;
    ItemMenu_SortItemIds(BUF, 3);
    CHECK(rd16(BUF) == 10 && rd16(BUF + 2) == 20 && rd16(BUF + 4) == 30 && alloc_size == 16 && freed == WORK,
          "ItemMenu_SortItemIds sorts 3 ids with a 16-byte work buffer");
}

static Context *fixture_return_context;

void fixture_thread_entry(void *argument)
{
    const char *mode = argument;
    volatile u64 *frame = __builtin_frame_address(0);
    OS_SaveContext(0x02000400);
    if (!strcmp(mode, "--unmapped-native-frame"))
        frame[0] = (u64)(uintptr_t)window_host(STACKS + STACKS_SIZE, 0);
    else if (!strcmp(mode, "--foreign-native-frame"))
        frame[0] = (u64)(uintptr_t)window_host(STACKS + STACKS_SIZE - 32, 0);
    else if (!strcmp(mode, "--cyclic-native-frame"))
        frame[0] = (u64)(uintptr_t)frame;
    context_switch(fixture_return_context);
    abort();
}

static khdays_ref fixture_stack_address;

static void fixture_stack_entry(void *argument)
{
    (void)argument;
    fixture_stack_address = khdays_reference(__builtin_frame_address(0));
    context_switch(fixture_return_context);
    abort();
}

static void test_context_stack_guards(void)
{
    SECTION("native context stack guards");
    const unsigned int page = (unsigned int)getpagesize();
    fixture_return_context = context_init();
    Context *left = context_create(fixture_stack_entry, NULL, page / 4);
    Context *right = context_create(fixture_stack_entry, NULL, page / 4);
    context_switch(left);
    khdays_ref left_page = fixture_stack_address - fixture_stack_address % page;
    context_switch(right);
    khdays_ref right_page = fixture_stack_address - fixture_stack_address % page;
    CHECK(window_range_accessible(left_page, page, 1) &&
          !window_range_accessible(left_page - page, page, 0), "first short context has a guard page");
    CHECK(right_page != left_page && window_range_accessible(right_page, page, 1) &&
          !window_range_accessible(right_page - page, page, 0), "second short context has a guard page");
    context_delete(left);
    Context *reused = context_create(fixture_stack_entry, NULL, page / 2);
    context_switch(reused);
    khdays_ref reused_page = fixture_stack_address - fixture_stack_address % page;
    CHECK(reused_page == left_page && !window_range_accessible(reused_page - page, page, 0),
          "equal page-rounded stack sizes reuse the protected allocation");
    context_delete(reused);
    context_delete(right);
}

static void test_context_pool(void)
{
    SECTION("native context stack reuse");
    enum { size_count = 10 };
    const size_t page = (size_t)getpagesize();
    Context *contexts[size_count];
    khdays_ref stack_frames[size_count];
    fixture_return_context = context_init();
    for (unsigned int i = 0; i < size_count; i++) {
        contexts[i] = context_create(fixture_stack_entry, NULL, (i + 2) * page);
        context_switch(contexts[i]);
        stack_frames[i] = fixture_stack_address;
    }
    for (unsigned int i = 0; i < size_count; i++)
        context_delete(contexts[i]);
    int all_reused = 1;
    for (unsigned int i = 0; i < size_count; i++) {
        Context *context = context_create(fixture_stack_entry, NULL, (i + 2) * page);
        context_switch(context);
        all_reused &= fixture_stack_address == stack_frames[i];
        context_delete(context);
    }
    CHECK(all_reused, "the pool retains stacks across ten different sizes");

    Context *larger = context_create(fixture_stack_entry, NULL, 24 * page);
    context_switch(larger);
    khdays_ref larger_frame = fixture_stack_address;
    Context *largest = context_create(fixture_stack_entry, NULL, 32 * page);
    context_delete(larger);
    context_delete(largest);

    Context *fresh = context_create(fixture_stack_entry, NULL, 21 * page);
    context_switch(fresh);
    CHECK(fixture_stack_address > larger_frame, "fresh stacks preserve larger blocks while the arena has room");
    size_t used_end = fixture_stack_address - fixture_stack_address % page + page;
    size_t remaining = STACKS + STACKS_SIZE - used_end;
    Context *filler = context_create(fixture_stack_entry, NULL, remaining - page);
    Context *smaller = context_create(fixture_stack_entry, NULL, 21 * page);
    context_switch(smaller);
    CHECK(fixture_stack_address == larger_frame, "a full arena reuses the smallest released stack that fits");
    context_delete(smaller);
    context_delete(filler);
    context_delete(fresh);

    Context *released = context_create(fixture_stack_entry, NULL, 2 * page);
    context_delete(released);
    context_delete(released);
    Context *first = context_create(fixture_stack_entry, NULL, 2 * page);
    Context *second = context_create(fixture_stack_entry, NULL, 2 * page);
    CHECK(first == released && second != first, "repeated release does not duplicate a pooled context");
    if (second != first)
        context_delete(second);
    context_delete(first);
}

static void test_task_lifecycle(void)
{
    SECTION("native task lifecycle");
    context_init();
    const khdays_ref base = 0x02004000;
    for (unsigned int i = 0; i < 600; i++)
        Task_InitializeResumeContext(base + i * 0x100);
    unsigned int completed = 0;
    for (unsigned int i = 0; i < 600; i++) {
        khdays_ref ctx = base + i * 0x100;
        wr32(ctx, TASK_FIXTURE_REF);
        wr32(ctx + 4, ctx);
        Task_InitializeResumeContext(ctx);
        completed += Task_SwitchResumeContext(0, ctx) == 0;
    }
    CHECK(completed == 600 && task_fixture_runs == 600,
          "600 returning tasks reuse the native task table");

    unsigned int stopped = 0;
    for (unsigned int i = 0; i < 600; i++) {
        khdays_ref ctx = base + i * 0x100;
        s32 delay = i % 2 ? -1 : 0;
        wr32(ctx + 8, delay ? TASK_FIXTURE_STOP_NEGATIVE : TASK_FIXTURE_STOP);
        stopped += Task_SwitchResumeContext(0, ctx) == delay;
    }
    CHECK(stopped == 600 && task_fixture_runs == 1200,
          "600 terminal yields release their native contexts");
    wr32(base + 8, TASK_FIXTURE_RETURN);
    CHECK(Task_SwitchResumeContext(0, base) == 0 && task_fixture_runs == 1201,
          "a terminal yield can be followed by a new coroutine at the same address");

    wr32(base + 8, TASK_FIXTURE_SUSPEND);
    CHECK(Task_SwitchResumeContext(0, base) == 2 && task_fixture_resumes == 0,
          "a positive yield suspends the running task");
    CHECK(Task_SwitchResumeContext(0, base) == 0 && task_fixture_resumes == 1,
          "a suspended task keeps its saved coroutine");

    CHECK(Task_SwitchResumeContext(0, base) == 2 && task_fixture_resumes == 1,
          "a new coroutine can suspend at the same task address");
    Task_InitializeResumeContext(base);
    wr32(base + 8, TASK_FIXTURE_RETURN);
    CHECK(Task_SwitchResumeContext(0, base) == 0 && task_fixture_resumes == 1,
          "resetting a suspended task starts a new coroutine");

    wr32(base + 8, TASK_FIXTURE_RESTART);
    CHECK(Task_SwitchResumeContext(0, base) == 1, "a running task can restart through its scheduler");
    CHECK(Task_SwitchResumeContext(0, base) == 0, "restart uses the new coroutine entry");
}

int main(int argc, char **argv)
{
    if (argc == 2 && !strcmp(argv[1], "--unmapped-thread-info")) {
        os_dump_threads();
        return 0;
    }
    if (window_init() != 0)
        return 2;
    if (argc == 2 && !strcmp(argv[1], "--task-lifecycle")) {
        test_task_lifecycle();
        return failures != 0;
    }
    if (argc == 2) {
        const u32 info = 0x0211e9c8;
        const u32 first = 0x02000400;
        const u32 second = 0x02000600;
        wr32(info + 4, first);
        wr32(info + 8, first);
        wr32(first + 0x64, 1);
        wr32(first + 0x68, second);
        wr32(first + 0x6c, 17);
        wr32(first + 0x70, 9);
        wr32(second + 0x64, 2);
        wr32(second + 0x6c, 23);
        if (!strcmp(argv[1], "--broken-thread-link"))
            wr32(first + 0x68, 0x03000000);
        else if (!strcmp(argv[1], "--cyclic-thread-list"))
            wr32(second + 0x68, first);
        else if (!strcmp(argv[1], "--overlong-thread-list")) {
            for (u32 t = first; t < first + 64 * 0x200; t += 0x200)
                wr32(t + 0x68, t + 0x200);
        } else if (!strcmp(argv[1], "--valid-native-frame") || !strcmp(argv[1], "--unmapped-native-frame") ||
                   !strcmp(argv[1], "--foreign-native-frame") || !strcmp(argv[1], "--cyclic-native-frame")) {
            fixture_return_context = context_init();
            Context *thread = context_create(fixture_thread_entry, argv[1], 0x80000);
            context_switch(thread);
        } else if (strcmp(argv[1], "--valid-thread-list")) {
            return 2;
        }
        os_dump_threads();
        return 0;
    }
    test_copy_fill();
    test_clear_copy_fixed();
    test_io();
    test_decompress();
    test_mtx();
    test_misc();
    test_qsort();
    test_softfloat();
    test_game_asm();
    test_context_stack_guards();
    test_context_pool();
    printf("%d checks, %d failed\n", checks, failures);
    return failures != 0;
}
