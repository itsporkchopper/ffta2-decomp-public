#include "types.h"
typedef struct { u8 pad0[8]; u32 pad1 : 22; u32 f : 1; } O;
typedef struct { s16 a; s16 b; u8 pad[0x154 - 4]; s32 w; u8 pad2[0x160 - 0x158]; } Buf;
typedef struct {
    u8 pad0[0x108]; s16 cur; s16 prev;
    u8 pad1[0x164 - 0x10c]; u8 *obj;
    u8 pad2[0x8390 - 0x168]; s8 f390; u8 pad3; u8 f392;
    u8 pad4[0x846c - 0x8393]; s32 n;
} S;
extern S *gWorldMap;
extern void WorldMap_DestroyNodeLabel(u32 a);
extern void WorldMap_SetNodeInfoPanelVisible(s32 v);
extern void WorldMap_LoadNodeGraTexture(s32 a, u32 b);
extern u32 func_020d3a5c(void);
extern void func_0204d684(u32 a, Buf *b);
extern s16 func_0204c7f0(Buf *b);
extern u32 func_020f5a20(u32 a);
extern O *UiElement_FindById(u8 *a, u32 b);
extern u32 Msg_GetString(u32 a, u32 b, u32 c);
extern void UiText_SetString(O *o, u32 t, u32 c);
extern u32 Text_GetNextSegment(u32 t);
void WorldMap_UpdateNodeInfoPanel(u8 *p, u32 x)
{
    s32 cur = gWorldMap->cur;
    s32 prev = gWorldMap->prev;
    if (prev != cur && cur >= 0) {
        s32 id;
        s32 id2;
        u32 t;
        s32 q;
        O *o1;
        O *o2;
        O *o3;
        O *o4;
        u32 r;
        Buf buf;
        q = cur + p[1];
        WorldMap_DestroyNodeLabel(0);
        gWorldMap->prev = gWorldMap->cur;
        id = q + 0x1388;
        if (q == 0x29) {
            if (func_020d3a5c() < 0x14a) {
                id = 0x1412;
            }
        }
        func_0204d684((u16)(s16)id, &buf);
        buf.a = 0x80;
        buf.b = gWorldMap->n - 1;
        buf.w = 1;
        *(s16 *)((u8 *)gWorldMap + 0x8388) = func_0204c7f0(&buf);
        r = func_020f5a20(q & 0xff);
        if (r == 0xffff) {
            id2 = q + 0xe8 + 0x8000;
        } else {
            id2 = r + 0xb8 + 0x8800;
        }
        o1 = UiElement_FindById(gWorldMap->obj + 0x24, 0xb);
        o2 = UiElement_FindById(gWorldMap->obj + 0x24, 0xe);
        o3 = UiElement_FindById(gWorldMap->obj + 0x24, 0xf);
        o4 = UiElement_FindById(gWorldMap->obj + 0x24, 0x10);
        t = Msg_GetString((u16)id2, 0, 0);
        UiText_SetString(o1, t, 0);
        o1->f = 1;
        if (t != 0) {
            t = Text_GetNextSegment(t);
        }
        o2->f = (t != 0);
        UiText_SetString(o2, t, 0);
        if (t != 0) {
            t = Text_GetNextSegment(t);
        }
        o3->f = (t != 0);
        UiText_SetString(o3, t, 0);
        if (t != 0) {
            t = Text_GetNextSegment(t);
        }
        o4->f = (t != 0);
        UiText_SetString(o4, t, 0);
        gWorldMap->f390 = 1;
        gWorldMap->f392 = 1;
        WorldMap_SetNodeInfoPanelVisible(1);
        WorldMap_LoadNodeGraTexture(gWorldMap->cur, x);
    }
    if (gWorldMap->cur < 0) {
        WorldMap_DestroyNodeLabel(0);
        if (gWorldMap->f390 != 0) {
            gWorldMap->f390 = 0;
            gWorldMap->f392 = 0;
            WorldMap_SetNodeInfoPanelVisible(0);
        }
        gWorldMap->prev = -1;
    }
}
