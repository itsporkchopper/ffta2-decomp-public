/* VRAM banks (port/runtime/vram.c): a bank's bytes follow it when VRAMCNT
 * moves it, it appears at every mirror, and an address with no bank reads
 * zero.   sh port/tests/vram_test.sh */
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
#include "io.h"
#include "vram.h"
#include "window.h"

unsigned char io_regs[IO_SIZE];
static int fails;

static void expect(const char *what, unsigned int got, unsigned int want)
{
    printf("%s %s: 0x%x (want 0x%x)\n", got == want ? "ok:  " : "FAIL:", what, got, want);
    fails += got != want;
}

static unsigned int rd(unsigned int a) { unsigned int v; memcpy(&v, window_host(a, 4), 4); return v; }
static void wr(unsigned int a, unsigned int v) { memcpy(window_host(a, 4), &v, 4); }
static void cnt(int bank, unsigned int v) { IO8(0x240 + bank + (bank >= VRAM_H)) = (unsigned char)v; vram_control_written(); }

int main(void)
{
    if (window_init() || window_map(0x05000000u, 0x03000000u) || vram_init())
        return 2;
    const khdays_ref diagnostic = 0x10000000u;
    const size_t page = (size_t)getpagesize();
    expect("reserved page is inaccessible", window_range_accessible(diagnostic, 1, 0), 0);
    expect("main RAM can cross adjacent mirrors",
           window_range_accessible(MAIN_RAM + MAIN_RAM_SIZE - 2, 4, 1), 1);
    expect("range beyond the address window is inaccessible", window_range_accessible(0xffffffffu, 2, 0), 0);
    if (window_map(diagnostic, 2 * page) || mprotect(window_host(diagnostic + (khdays_ref)page, page), page, PROT_READ))
        return 2;
    expect("read can span mapping protections", window_range_accessible(diagnostic, 2 * page, 0), 1);
    expect("read-only page blocks a cross-page write", window_range_accessible(diagnostic, 2 * page, 1), 0);
    expect("first page remains writable", window_range_accessible(diagnostic, page, 1), 1);
    if (mprotect(window_host(diagnostic + (khdays_ref)page, page), page, PROT_NONE))
        return 2;
    expect("guard page blocks a cross-page read", window_range_accessible(diagnostic, 2 * page, 0), 0);
    cnt(VRAM_A, 0x80);                                  /* A at LCDC 0x06800000 */
    wr(0x06800010, 0x12345678);
    expect("A in LCDC", rd(0x06800010), 0x12345678);
    cnt(VRAM_A, 0x81 | 1 << 3);                         /* A to engine A BG at offset 0x20000 */
    expect("A moved to BG + 0x20000", rd(0x06020010), 0x12345678);
    expect("A's BG mirror (+512 KB)", rd(0x060a0010), 0x12345678);
    expect("VRAM remap is writable", window_range_accessible(0x060a0010, 4, 1), 1);
    expect("LCDC after the move reads zero", rd(0x06800010), 0);
    wr(0x060a0020, 0xcafe);                             /* a store through the mirror */
    expect("store through the mirror", rd(0x06020020), 0xcafe);
    cnt(VRAM_A, 0x83);                                  /* A to texture slot 0: the ARM9 cannot see it */
    expect("BG with A as a texture reads zero", rd(0x06020010), 0);
    unsigned int k;
    memcpy(&k, vram_bank(VRAM_A) + 0x10, 4);
    expect("A keeps its bytes as a texture", k, 0x12345678);
    expect("A's place is a texture slot", (unsigned int)vram_place(VRAM_A).use, VRAM_TEXTURE);
    cnt(VRAM_I, 0x81);                                  /* I at engine B BG + 0x8000 (0x248 is H, 0x249 I) */
    wr(0x06208004, 0x55);
    memcpy(&k, vram_bank(VRAM_I) + 4, 4);
    expect("I at engine B BG + 0x8000", k, 0x55);
    cnt(VRAM_F, 0x81 | 3 << 3);                         /* F (16 KB) at ABG 0x4000 + 0x10000 */
    wr(0x06014000, 0x77);
    memcpy(&k, vram_bank(VRAM_F), 4);
    expect("F at ABG + 0x14000", k, 0x77);
    return fails != 0;
}
