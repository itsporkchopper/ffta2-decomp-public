#include "types.h"

typedef struct E {
    s32 used;
    s32 f4;
    u8 f8[0x30];
    s32 f38;
    s32 f3c;
    s32 f40;
    s32 f44;
    u8 pad48[4];
} E;

typedef struct G {
    u8 pad[0x118];
    E e[4];
} G;

extern G *gWorldMapMiniRuntimeState;
extern void EfxCommon_SetHandlePlaybackAndDrawingEnabled(s32, s32);
extern void MTX_Identity43_(void *);
extern void MTX_TransApply43(void *, void *, s32, s32, s32);
extern void MTX_ScaleApply43(void *, void *, s32, s32, s32);
extern void WorldMapMini_DrawSprites(void);

#pragma opt_strength_reduction off
void WorldMapMini_UpdateEffectTransformsAndSprites(void)
{
    s32 i;
    if (gWorldMapMiniRuntimeState == 0) return;
    i = 0;
    goto cond;
body:
    {
        E *e = &gWorldMapMiniRuntimeState->e[i];
        if (e->used != 0) {
            EfxCommon_SetHandlePlaybackAndDrawingEnabled(e->f4, e->f3c);
            MTX_Identity43_(e->f8);
            MTX_TransApply43(e->f8, e->f8, (e->f40 << 12) / 100, ((-e->f44) << 12) / 100, -e->f38);
            MTX_ScaleApply43(e->f8, e->f8, 0x1000, 0x1000, 0x1000);
        }
    }
    i++;
cond:
    if (i < 4) goto body;
    WorldMapMini_DrawSprites();
}
#pragma opt_strength_reduction reset
