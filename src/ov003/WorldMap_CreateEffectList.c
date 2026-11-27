#include "types.h"
#pragma opt_propagation off
#pragma opt_strength_reduction off

typedef struct Slot {
    s16 h0, h2;
    s32 f4, f8;
    u8 padc[4];
    s32 f10;
    u8 pad14[0x44 - 0x14];
    s32 f44, f48;
} Slot;
typedef struct G {
    u8 pad0[0xd8]; u8 *fd8;
    u8 pad1[0x254 - 0xdc]; Slot *f254[32];
    s32 f2d4;
} G;
typedef struct { s16 x, y; } P;

extern G *gWorldMap;
extern s8 gWorldMapAreaPointIndices[];
extern s32 SaveData_GetFlag(u32);
extern Slot *WorldMap_AllocateEffectSlot(void);
extern s32 EfxCommon_CreateInstanceHandleThunk(s32, void *, void *);
extern void EfxCommon_StartCachedInstanceSequenceFromByteId(s32, s32);

void WorldMap_CreateEffectList(void)
{
    s32 id;
    s32 i;
    s32 v;
    P *tab;
    Slot *s;
    s32 off;
    P *q;
    id = 0x63a;
    i = 0;
    tab = (P *)(gWorldMap->fd8 + 8);
    gWorldMap->f2d4 = 0;
    goto cond;
body:
    if (SaveData_GetFlag((u16)id) != 0) {
        v = gWorldMapAreaPointIndices[i];
        if (v > -1) {
            off = v << 2;
            q = (P *)((u8 *)tab + off);
            s = WorldMap_AllocateEffectSlot();
            gWorldMap->f254[gWorldMap->f2d4] = s;
            gWorldMap->f2d4++;
            s->f44 = 0x1000;
            s->h2 = 0;
            s->f4 = *(s16 *)((u8 *)tab + off) << 12;
            s->f8 = q->y << 12;
            s->f48 = 0x15bf0;
            s->f10 = EfxCommon_CreateInstanceHandleThunk(12, (u8 *)s + 0x14, (u8 *)s + 0x4c);
            EfxCommon_StartCachedInstanceSequenceFromByteId(s->f10, 1);
        }
    }
    id++;
    i++;
cond:
    if (id <= 0x63a + 0x19) goto body;
}
