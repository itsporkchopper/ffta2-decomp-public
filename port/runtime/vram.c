/* VRAM banks (vram.h). khdays-port keeps a visible bank's bytes in its
 * window and copies them out and back in when VRAMCNT moves it; here each
 * bank is a shared-memory object, so a move is a remap and the display reads
 * every bank through its permanent host mapping. Mirrors are mapped too
 * (GBATEK: the BG and OBJ areas repeat through their 2 MB ranges). */
#include "vram.h"

#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

#include "io.h"
#include "window.h"

static const size_t sizes[VRAM_BANKS] = {
    0x20000, 0x20000, 0x20000, 0x20000, 0x10000, 0x4000, 0x4000, 0x8000, 0x4000,
};
static const unsigned int lcdc[VRAM_BANKS] = {
    0x06800000, 0x06820000, 0x06840000, 0x06860000, 0x06880000, 0x06890000, 0x06894000, 0x06898000, 0x068a0000,
};
static int fds[VRAM_BANKS];
static unsigned char *host[VRAM_BANKS];
static VramPlace places[VRAM_BANKS];
static unsigned char current[VRAM_BANKS];

/* each area: its base and the span through which it mirrors */
static unsigned int area_base(int use)
{
    switch (use) {
    case VRAM_ABG: return 0x06000000;
    case VRAM_BBG: return 0x06200000;
    case VRAM_AOBJ: return 0x06400000;
    case VRAM_BOBJ: return 0x06600000;
    default: return 0;
    }
}

static unsigned int area_repeat(int use)
{
    switch (use) {
    case VRAM_ABG: return 0x80000;  /* 512 KB, through 0x061fffff */
    case VRAM_BBG: return 0x20000;  /* 128 KB, through 0x063fffff */
    case VRAM_AOBJ: return 0x40000; /* 256 KB, through 0x065fffff */
    case VRAM_BOBJ: return 0x20000; /* 128 KB, through 0x067fffff */
    default: return 0;
    }
}

/* the bank's use from its VRAMCNT byte (GBATEK "VRAMCNT_A..I") */
static VramPlace decode(int bank, unsigned int cnt)
{
    VramPlace p = {VRAM_OFF, 0, 0};
    if (!(cnt & 0x80))
        return p;
    unsigned int mst = cnt & (bank <= VRAM_B || bank >= VRAM_H ? 3 : 7), ofs = (cnt >> 3) & 3;
    if (mst == 0) {
        p.use = VRAM_LCDC;
        p.address = lcdc[bank];
        return p;
    }
    switch (bank) {
    case VRAM_A: case VRAM_B: case VRAM_C: case VRAM_D:
        if (mst == 1) p.use = VRAM_ABG, p.slot = 0x20000 * ofs;
        else if (mst == 2 && bank <= VRAM_B) p.use = VRAM_AOBJ, p.slot = 0x20000 * (ofs & 1);
        else if (mst == 2) p.use = VRAM_ARM7, p.slot = ofs & 1;
        else if (mst == 3) p.use = VRAM_TEXTURE, p.slot = ofs;
        else if (mst == 4 && bank == VRAM_C) p.use = VRAM_BBG;
        else if (mst == 4 && bank == VRAM_D) p.use = VRAM_BOBJ;
        break;
    case VRAM_E:
        if (mst == 1) p.use = VRAM_ABG;
        else if (mst == 2) p.use = VRAM_AOBJ;
        else if (mst == 3) p.use = VRAM_TEXPAL;
        else if (mst == 4) p.use = VRAM_ABG_EXTPAL;
        break;
    case VRAM_F: case VRAM_G:
        if (mst == 1) p.use = VRAM_ABG, p.slot = 0x4000 * (ofs & 1) + 0x10000 * (ofs >> 1);
        else if (mst == 2) p.use = VRAM_AOBJ, p.slot = 0x4000 * (ofs & 1) + 0x10000 * (ofs >> 1);
        else if (mst == 3) p.use = VRAM_TEXPAL, p.slot = (ofs & 1) + 4 * (ofs >> 1);
        else if (mst == 4) p.use = VRAM_ABG_EXTPAL, p.slot = 2 * (ofs & 1);
        else if (mst == 5) p.use = VRAM_AOBJ_EXTPAL;
        break;
    case VRAM_H:
        if (mst == 1) p.use = VRAM_BBG;
        else if (mst == 2) p.use = VRAM_BBG_EXTPAL;
        break;
    case VRAM_I:
        if (mst == 1) p.use = VRAM_BBG, p.slot = 0x8000;
        else if (mst == 2) p.use = VRAM_BOBJ;
        else if (mst == 3) p.use = VRAM_BOBJ_EXTPAL;
        break;
    }
    if (area_base(p.use))
        p.address = area_base(p.use) + p.slot;
    return p;
}

static int map_at(unsigned int at, size_t size, int fd)
{
    void *want = window_host(at, size);
    void *got = mmap(want, size, PROT_READ | PROT_WRITE,
                     MAP_FIXED | (fd < 0 ? MAP_ANON | MAP_PRIVATE : MAP_SHARED), fd, 0);
    if (got == MAP_FAILED) {
        perror("vram: mmap");
        return -1;
    }
    return 0;
}

/* every ARM9 address the bank appears at, through the area's mirrors */
static int each_address(int bank, VramPlace p, int fd)
{
    if (p.use == VRAM_LCDC)
        return map_at(p.address, sizes[bank], fd);
    unsigned int repeat = area_repeat(p.use);
    if (!repeat)
        return 0;
    for (unsigned int at = p.address; at < area_base(p.use) + 0x200000; at += repeat)
        if (map_at(at, sizes[bank], fd))
            return -1;
    return 0;
}

int vram_init(void)
{
    for (int b = 0; b < VRAM_BANKS; b++) {
        char name[64];
        snprintf(name, sizeof name, "/ffta2-vram%c-%d", 'a' + b, (int)getpid());
        fds[b] = shm_open(name, O_RDWR | O_CREAT | O_EXCL, 0600);
        if (fds[b] < 0) {
            perror("vram: shm_open");
            return -1;
        }
        shm_unlink(name);
        if (ftruncate(fds[b], (off_t)sizes[b]) != 0) {
            perror("vram: ftruncate");
            return -1;
        }
        host[b] = mmap(NULL, sizes[b], PROT_READ | PROT_WRITE, MAP_SHARED, fds[b], 0);
        if (host[b] == MAP_FAILED) {
            perror("vram: mmap");
            return -1;
        }
        places[b].use = VRAM_OFF;
        current[b] = 0;
    }
    return 0;
}

void vram_control_written(void)
{
    unsigned char next[VRAM_BANKS];
    int changed = 0;
    for (int b = 0; b < VRAM_BANKS; b++) {
        next[b] = IO8(0x240 + b + (b >= VRAM_H)); /* 0x247 is WRAMCNT: H and I sit at 0x248, 0x249 */
        changed |= next[b] != current[b];
    }
    if (!changed)
        return;
    /* every old placement back to no bank (reads zero), then every new one
     * mapped: a bank that moved is never in two places at once */
    for (int b = 0; b < VRAM_BANKS; b++)
        if (places[b].use != VRAM_OFF && each_address(b, places[b], -1))
            return;
    for (int b = 0; b < VRAM_BANKS; b++) {
        current[b] = next[b];
        places[b] = decode(b, next[b]);
    }
    for (int b = 0; b < VRAM_BANKS; b++)
        if (places[b].use != VRAM_OFF && each_address(b, places[b], fds[b]))
            return;
}

unsigned char *vram_bank(int bank) { return host[bank]; }
size_t vram_bank_size(int bank) { return sizes[bank]; }
VramPlace vram_place(int bank) { return places[bank]; }
