#include "types.h"
#pragma opt_propagation off
#pragma opt_lifetimes off

typedef struct O {
    u8 pad0[8];
    u32 lo : 22;
    u32 b22 : 1;
} O;
typedef struct G {
    u8 pad0[0x100]; s16 h100; s16 h102; s16 h104;
    u8 pad1[0x168 - 0x106]; u8 *f168;
    u8 pad2[0x837c - 0x16c]; s16 h837c;
    u8 pad3[0x8393 - 0x837e]; s8 b8393;
} G;

extern G *gWorldMap;
extern void WorldMap_DestroyAreaLabel(void);
extern void WorldMap_CreateCursorAreaLabel(void);
extern void WorldMap_SetAreaInfoPanelVisible(s32);
extern s32 func_020cad30(s32);
extern O *UiElement_FindById(void *, s32);
extern void *Msg_GetString(u32, s32, void *);
extern void UiText_SetString(O *, void *, s32);
extern O *Text_GetNextSegment(void *);

void WorldMap_UpdateCursorAreaInfo(void)
{
    O *a;
    G *g;
    void *r7;
    s32 sp0;
    s32 v;
    O *c;
    O *b;
    s32 id;

    if (gWorldMap->h837c == -1) {
        if (gWorldMap->h100 != 0) {
            gWorldMap->h104 = gWorldMap->h100 - 1;
        }
    }
    if (gWorldMap->h104 == gWorldMap->h100) return;
    gWorldMap->h104 = gWorldMap->h100;
    WorldMap_DestroyAreaLabel();
    if (gWorldMap->h100 != 0) {
        WorldMap_CreateCursorAreaLabel();
    }
    g = gWorldMap;
    if (g->h100 != 0) {
        if (func_020cad30(g->h100) == 0) return;
        g = gWorldMap;
        id = g->h100;
        sp0 = 0;
        v = id + 0x7d00;
        a = UiElement_FindById(g->f168 + 0x24, 4);
        b = UiElement_FindById(gWorldMap->f168 + 0x24, 5);
        c = UiElement_FindById(gWorldMap->f168 + 0x24, 6);
        r7 = Msg_GetString((u16)v, 0, &sp0);
        UiText_SetString(a, r7, sp0);
        a->b22 = 1;
        a = Text_GetNextSegment(r7);
        b->b22 = (a != 0);
        if (a != 0) {
            UiText_SetString(b, a, sp0);
        } else {
            UiText_SetString(b, 0, 0);
        }
        if (a != 0) {
            a = Text_GetNextSegment(a);
            c->b22 = (a != 0);
            if (a != 0) {
                UiText_SetString(c, a, sp0);
            } else {
                UiText_SetString(c, 0, 0);
            }
        } else {
            UiText_SetString(c, 0, 0);
            c->b22 = 0;
        }
        gWorldMap->b8393 = 1;
        WorldMap_SetAreaInfoPanelVisible(1);
        return;
    }
    if (g->b8393 == 0) return;
    gWorldMap->b8393 = 0;
    WorldMap_SetAreaInfoPanelVisible(0);
}
