#include "types.h"

typedef struct {
    u32 arm9Src;
    u32 pad4;
    u32 arm9Ram;
    u32 arm9Size;
    u32 arm7Src;
    u32 pad14;
    u32 arm7Ram;
    u32 arm7Size;
} Hdr;

extern void OSi_ReadCardRom32(u32, void *, u32);
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void DC_StoreAll(void);
extern void DC_InvalidateAll(void);
extern void IC_InvalidateAll(void);
extern void DC_WaitWriteBufferEmpty(void);

void OSi_ReloadRomData(void) {
    u32 off = *(u32 *)0x27ffc2c;
    Hdr *h;
    u32 a9src, a9ram, a9size, a7src, a7ram, a7size;
    u32 old;
    if (off >= 0x8000) {
        OSi_ReadCardRom32(off, (void *)0x27ffe00, 0x160);
    }
    h = (Hdr *)0x27ffe20;
    a9src = h->arm9Src;
    a9ram = h->arm9Ram;
    a9size = h->arm9Size;
    a7src = h->arm7Src;
    a7ram = h->arm7Ram;
    a7size = h->arm7Size;
    old = OS_DisableInterrupts();
    DC_StoreAll();
    DC_InvalidateAll();
    OS_RestoreInterrupts(old);
    IC_InvalidateAll();
    DC_WaitWriteBufferEmpty();
    a9src += off;
    if (a9src < 0x8000) {
        u32 d = 0x8000 - a9src;
        a9ram += d;
        a9size -= d;
        a9src = 0x8000;
    }
    OSi_ReadCardRom32(a9src, (void *)a9ram, a9size);
    OSi_ReadCardRom32(a7src + off, (void *)a7ram, a7size);
}
