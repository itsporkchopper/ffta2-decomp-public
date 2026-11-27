#include "types.h"

typedef struct {
    u32 w0;
    u32 w4;
    u32 w8;
} It;

typedef struct {
    It *e[4];
    u32 w10;
    u8 pad14[0x50 - 0x14];
    void *p50;
} Grp;

extern void ItemMenu_FormatItemHelp(void *, void *, s32, void *, s32);

void PartyMenu_UpdateBankedItemHelp(u8 *self, s32 flag) {
    Grp *g = *(Grp **)(self + 0x218);
    s32 i;
    if (g == 0) {
        return;
    }
    i = 0;
    goto cond;
body:
    {
        It *it = g->e[i];
        i++;
        if (it != 0) {
            it->w8 &= ~0x400000;
        }
    }
cond:
    if (i < 4) goto body;
    if (flag != 0) {
        ItemMenu_FormatItemHelp(g->p50, g, flag, &g->w10, 0x3e);
    }
}
