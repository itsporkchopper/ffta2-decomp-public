#include "types.h"

typedef struct E {
    s8 used;
    u8 b1;
    s16 h2;
    s16 h4;
    s16 h6;
    u8 pad[2];
} E;

typedef struct S8 {
    u32 a;
    u32 b;
} S8;

typedef struct G {
    u8 pad0[0x264];
    E e[0x30];
    u8 pad_[0x444 - 0x264 - 0x1e0];
    u32 f444;
    u8 pad448[0x53c - 0x448];
    S8 *f53c;
} G;

extern G *gWorldMapMiniRuntimeState;
extern void SubOam_ClearRange(s32, s32);
extern void MenuGraphics_DrawSubSprites(s32, S8 *, s32, s32, u32, u32, s32, u32);
extern void MenuGraphics_QueueSubOam(void);

#pragma opt_strength_reduction off
void WorldMapMini_DrawSprites(void)
{
    s32 i;
    if (gWorldMapMiniRuntimeState->f444 == 0) {
        return;
    }
    SubOam_ClearRange(0, -1);
    i = 0;
    goto cond;
body: {
        G *g = gWorldMapMiniRuntimeState;
        E *e = &g->e[i];
        if (e->used != 0) {
            MenuGraphics_DrawSubSprites(-1, g->f53c + e->h6, e->h2, e->h4, e->b1, 0, -1, 0);
        }
    }
    i++;
cond:
    if (i < 0x30) goto body;
    MenuGraphics_QueueSubOam();
}
#pragma opt_strength_reduction reset
