/* The DS's nine VRAM banks (GBATEK "DS Memory Control - VRAM"). Each bank
 * is one shared-memory object, mapped wherever its VRAMCNT puts it in the
 * ARM9's address space (LCDC, a BG or OBJ area) and also, always, at a
 * fixed host address for the display: a remap moves no bytes, and banks
 * the ARM9 cannot see (texture slots, extended palettes) stay readable. */
#ifndef PORT_VRAM_H
#define PORT_VRAM_H

#include <stddef.h>

enum { VRAM_A, VRAM_B, VRAM_C, VRAM_D, VRAM_E, VRAM_F, VRAM_G, VRAM_H, VRAM_I, VRAM_BANKS };

/* where a bank is used, from its VRAMCNT */
enum {
    VRAM_OFF,        /* disabled */
    VRAM_LCDC,       /* plain memory at 0x06800000 + its LCDC offset */
    VRAM_ABG,        /* engine A BG (0x06000000) */
    VRAM_AOBJ,       /* engine A OBJ (0x06400000) */
    VRAM_BBG,        /* engine B BG (0x06200000) */
    VRAM_BOBJ,       /* engine B OBJ (0x06600000) */
    VRAM_ARM7,       /* the ARM7's (C, D) */
    VRAM_TEXTURE,    /* 3D texture slot */
    VRAM_TEXPAL,     /* 3D texture palette slot */
    VRAM_ABG_EXTPAL, VRAM_AOBJ_EXTPAL, VRAM_BBG_EXTPAL, VRAM_BOBJ_EXTPAL,
};

typedef struct {
    int use;              /* VRAM_* above */
    unsigned int address; /* the ARM9 address when the ARM9 sees it, else 0 */
    unsigned int slot;    /* the slot (texture, texture palette, extended palette) or BG/OBJ byte offset */
} VramPlace;

int vram_init(void);                /* after window_init; banks zeroed, all disabled */
void vram_control_written(void);    /* any of VRAMCNT_A-I (0x04000240-0x04000249) changed */
unsigned char *vram_bank(int bank); /* the bank's bytes, wherever it is mapped */
size_t vram_bank_size(int bank);
VramPlace vram_place(int bank);

#endif
