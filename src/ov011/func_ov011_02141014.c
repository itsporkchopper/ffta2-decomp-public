#include "types.h"

typedef struct {
    u8 pad0[0x6c];
    void *p;
    u8 pad70[0x61c - 0x70];
    u32 w61c;
} G;

extern G *gPartyMenu;
extern s32 func_ov011_02142d54(void *);
extern void Task_Kill(void *);

void func_ov011_02141014(void *a) {
    G *g = gPartyMenu;
    if (func_ov011_02142d54(g->p) == 0) return;
    Task_Kill(a);
    g->w61c = 0;
}
