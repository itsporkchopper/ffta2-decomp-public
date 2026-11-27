#include "types.h"

typedef struct {
    u8 pad0[0x70];
} Ent;

typedef struct {
    u8 pad0[8];
    Ent *e8;
    u8 pad0c[0x18 - 0xc];
    void *p18;
    u8 pad1c[0x145 - 0x1c];
    s8 b145;
} G;

extern G gMenuUnitListRuntimeHeader;
extern void MenuUnitSprite_ReleaseEntryAnimation(Ent *);
extern void Mem_Free(void *);

void MenuUnitList_ReleaseEntryStorage(void) {
    G *g = &gMenuUnitListRuntimeHeader;
    Ent *e = g->e8;
    s32 i = 0;
    goto cond;
body:
    MenuUnitSprite_ReleaseEntryAnimation(e);
    i++;
    e++;
cond:
    if (i < g->b145) goto body;
    if (g->e8 != 0) {
        Mem_Free(g->e8);
        g->e8 = 0;
    }
    if (g->p18 != 0) {
        Mem_Free(g->p18);
        g->p18 = 0;
    }
}
