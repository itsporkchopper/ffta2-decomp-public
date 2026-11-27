#include "types.h"

typedef struct CB {
    u8 pad[0xc];
    void (*f)(s32);
} CB;

typedef struct G {
    u8 pad0[0x100];
    s32 f100;
    u8 pad104[0x380];
    u8 *f484;
    u8 pad488[0x144];
    u8 f5cc[8];
} G;

extern G *gWorldMapMiniRuntimeState;
extern u8 *Auction_GetSavedState(void);
extern s32 Auction_GetAssignmentGroupFlagMaskOne(s32);
extern u8 *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void Mem_Free(void *);
extern s32 ItemIcon_StartTextureRead(void *, u32);
extern s32 ItemIcon_PollLoads(void);
extern void Graphics_ConvertIndexedImageToTiles(void *, void *, s32, s32, s32, s32, s32);
extern void memcpy(void *, void *, s32);

#pragma opt_strength_reduction off
void WorldMapMini_LoadDetailItemIconTiles(CB *a)
{
    u8 tmp[0x80];
    s32 i;
    s32 r;
    s32 j;
    u8 *p;
    u8 *buf;
    p = Auction_GetSavedState();
    if (Auction_GetAssignmentGroupFlagMaskOne(gWorldMapMiniRuntimeState->f100) == 0) return;
    buf = Mem_AllocFromHeap(6, 0x200, 3, 1);
    j = 0;
    i = 0;
    goto cond;
body:
    {
        s32 v = ((s8 *)(p + gWorldMapMiniRuntimeState->f100 * 5 + 0x74))[i];
        if (v == 0) goto done;
        r = ItemIcon_StartTextureRead(tmp, ((u16 *)p)[v + 0x16]);
    w:
        if (ItemIcon_PollLoads() == 0) { a->f(1); goto w; }
        gWorldMapMiniRuntimeState->f5cc[j] = r + 13;
        r = 0;
        Graphics_ConvertIndexedImageToTiles(buf + j * 0x80, tmp, r, 3, 16, 16, r);
        j++;
        i++;
    }
cond:
    if (i < 5) goto body;
done:
    memcpy(gWorldMapMiniRuntimeState->f484 + 0x6000, buf, 0x200);
    Mem_Free(buf);
}
#pragma opt_strength_reduction reset
