/* Boot (docs/native/design.md "Runtime"): what the DS's BIOS, firmware and
 * the game's crt0 (src/main/Entry.s) do before main, done natively: the
 * memory map, the ARM9 image from the user's ROM at its load address, the
 * system area the boot leaves in main RAM, then Entry's steps in order,
 * calling the game's own C for each (autoload, .bss, the static
 * initialisers, NitroStartUp) and finally its main. */
#define CHIP_ID_MELONDS 0x00007fc2u /* melonDS's cartridge chip ID (card.c returns the same) */
#include "boot.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "card.h"
#include "hal.h"
#include "io.h"

#define PARAMS 0x02000ba0u /* the module parameters Entry reads */

extern void _fp_init(void);
extern void NitroStartUp(void);
extern void khdays_ds___call_static_initializers(void);
extern void khdays_ds_main(void);
extern void MIi_UncompressBackward(khdays_ref end);

static u32 hdr32(const unsigned char *rom, u32 o) { u32 v; memcpy(&v, rom + o, 4); return v; }

int boot_map(void)
{
    /* shared WRAM; palettes, VRAM, OAM; the GBA slot (empty) */
    return window_map(0x03000000u, 0x01000000u) || window_map(0x05000000u, 0x03000000u) ||
           window_map(0x08000000u, 0x03000000u);
}

int boot_load(void)
{
    unsigned int size;
    const unsigned char *rom = card_rom(&size);
    if (!rom || size < 0x200) {
        fprintf(stderr, "boot: no ROM\n");
        return -1;
    }
    u32 arm9_off = hdr32(rom, 0x20), arm9_ram = hdr32(rom, 0x28), arm9_size = hdr32(rom, 0x2c);
    if (arm9_off + arm9_size > size || arm9_ram < 0x02000000u || arm9_ram + arm9_size > 0x02400000u) {
        fprintf(stderr, "boot: the ROM's ARM9 binary does not fit\n");
        return -1;
    }
    memcpy(window_host(arm9_ram, arm9_size), rom + arm9_off, arm9_size);
    /* the system area the boot leaves (GBATEK "DS Memory Map", "BIOS RAM
     * usage"): the card header at 0x027ffe00, the chip ID, boot indicator,
     * lock IDs all free, the firmware's user settings (English) */
    memcpy(window_host(0x027ffe00u, 0x170), rom, 0x170);
    memcpy(window_host(0x027ffa80u, 0x160), rom, 0x160); /* the second header copy */
    /* the chip ID as melonDS reports it, the header's and secure area's
     * CRC16s beside it, the ARM7 BIOS CRC16 (GBATEK 027FF850h) */
    for (unsigned int b = 0x027ff800u; b <= 0x027ffc00u; b += 0x400) {
        wr32(b, CHIP_ID_MELONDS);
        wr32(b + 4, CHIP_ID_MELONDS);
        wr16(b + 8, (unsigned short)(rom[0x15e] | rom[0x15f] << 8));
        wr16(b + 10, (unsigned short)(rom[0x6c] | rom[0x6d] << 8));
    }
    wr16(0x027ff850u, 0x5835);
    wr16(0x027ffc10u, 0x5835);
    /* the firmware's user settings as melonDS emulates them (version 5,
     * nickname "melonDS", English, its touch screen calibration): the SDK
     * takes the language and the TP calibration from here */
    static const unsigned char user_settings[0x70] = {0x05, 0x00, 0x00, 0x01, 0x01, 0x00, 0x6d, 0x00, 0x65, 0x00, 0x6c, 0x00, 0x6f, 0x00, 0x6e, 0x00, 0x44, 0x00, 0x53, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xf0, 0x0f, 0xf0, 0x0b, 0xff, 0xbf, 0x31, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    memcpy(window_host(0x027ffc80u, sizeof user_settings), user_settings, sizeof user_settings);
    wr16(0x027ffc40u, 1);
    wr32(0x027fffb0u, 0xffffffffu);
    wr32(0x027fffb4u, 0xffffffffu);
    wr16(0x027ffc30u, 0xffff);  /* the GBA slot's header copy: no cartridge */
    /* the ARM9 BIOS page: nothing of the BIOS but the Nintendo logo at
     * 0xffff0020, which CTRDG compares the slot's header with; it is the
     * same 0x9c bytes as the card header's logo (0xc0) */
    if (window_map(0xffff0000u, 0x1000) != 0)
        return -1;
    /* an empty GBA slot reads as all ones (melonDS); the SDK reads the
     * header and CTRDG_IsExisting probes it */
    memset(window_host(0x08000000u, 0x10000), 0xff, 0x10000);
    memset(window_host(0x0a000000u, 0x10000), 0xff, 0x10000);
    wr8(0x027ff869u, 0xfe); /* left by melonDS's boot (GBATEK 027FF860h: ARM7 related) */
    wr8(0x027ff86au, 0x01);
    memcpy(window_host(0xffff0020u, 0x9c), rom + 0xc0, 0x9c);
    return 0;
}

/* Entry, after its CP15 and stack setup (no-ops natively) */
void boot_entry(void)
{
    khdays_vstore32(0x04000208, 0); /* IME off */
    memset(window_host(0x027e0000u, 0x4000), 0, 0x4000); /* DTCM */
    memset(window_host(0x05000000u, 0x400), 0, 0x400);   /* palettes */
    for (u32 i = 0; i < 0x400; i += 4)
        wr32(0x07000000u + i, 0x200);                     /* OAM: every sprite hidden */
    if (rd32(PARAMS + 0x14))
        MIi_UncompressBackward(rd32(PARAMS + 0x14));
    /* Crt_LoadAutoloadSections: each entry (destination, size, .bss size)
     * copied from the static image, its .bss cleared; then the callback */
    u32 list = rd32(PARAMS), end = rd32(PARAMS + 4), src = rd32(PARAMS + 8);
    while (list != end) {
        u32 dst = rd32(list), size = rd32(list + 4), bss = rd32(list + 8);
        list += 12;
        memmove(window_host(dst, size), window_host(src, size), size);
        src += size;
        memset(window_host(dst + size, bss), 0, bss);
    }
    /* AutoloadCallback (0x02000aac) is `bx lr` */
    /* the static module's .bss */
    u32 bss = rd32(PARAMS + 0x0c), bss_end = rd32(PARAMS + 0x10);
    if (bss_end > bss)
        memset(window_host(bss, bss_end - bss), 0, bss_end - bss);
    wr32(0x027fff9cu, 0);
    wr32(0x027e0000u + 0x3ffc, 0x01ff8000u); /* the IRQ vector: Interrupt_DispatchPendingHandler */
    _fp_init();
    NitroStartUp();
    khdays_ds___call_static_initializers();
    khdays_ds_main();
    fprintf(stderr, "boot: main returned\n");
    exit(0);
}
