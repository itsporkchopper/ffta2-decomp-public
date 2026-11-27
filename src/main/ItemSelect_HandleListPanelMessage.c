#include "types.h"

typedef struct { u16 a, b; } Pt;

typedef struct { Pt p[4]; } L;

typedef struct {
    u8 pad[0x24];
    u8 f24[0x58];
    u8 b7c;
    u8 pad7d[3];
    u32 f80_0 : 1;
    s32 f80_1 : 1;
    u32 f80_2 : 1;
    u32 f80_3 : 1;
    s32 f80_4 : 1;
    u8 b84;
    u8 pad85[0x98 - 0x85];
    u8 f98[0x14c];
    void *f1e4;
    struct T *f1e8;
    struct Q *f1ec;
} O;

typedef struct T {
    u8 pad[0x7c];
    s32 f7c;
    u8 pad80[0xb9 - 0x80];
    s8 bb9;
    u8 pad_ba[5];
    u8 bbf;
} T;

typedef struct Q {
    u8 pad[0x408];
    u8 b408;
} Q;

typedef struct {
    u32 f0;
    u32 f4;
} Msg;

typedef struct {
    u8 b0;
    u8 pad[3];
    s32 f4;
    void *f8;
    Q *fc;
    u32 f10;
} A;

typedef struct {
    u8 pad[4];
    s16 h4;
    s16 h6;
    u16 h8;
    u16 ha;
} Z;

typedef struct {
    u8 pad[8];
    u32 f8;
    u32 fc;
    u32 f10;
    void *f14;
} E;

extern const L gItemSelectListPanelTransitionPreset;
extern s32 ItemSelect_DrawItemListRow();

extern Z *UiElements_BuildFromLayout(void *a, void *b, s32 c, void *d);
extern E *UiElement_FindById(void *p, u32 id);
extern void UiList_SetItemDrawCallback(void *p, void *fn);
extern s32 ResourceLoad_GetItemIconTexture(u32 v);
extern void UiImage_SetTexture(void *p, s32 v);
extern void *Mem_AllocFromHeap(s32 a, s32 b, s32 c, s32 d);
extern void Mem_Free(void *p);
extern void ItemSelect_SetListContents(void *o, s32 a);
extern void UiList_InitHitRects(void *p, void *q, s32 a, s32 b);
extern void HitRects_Register(void *p);
extern void HitRects_Unregister(void *p);
extern void UiObj_SetRect(void *o, s16 a, s16 b, s32 c, u16 d);
extern void UiObj_ConfigureTransitions(void *o, void *p);
extern void UiObj_ShowTree(void *o);
extern void UiObj_Destroy(void *o);
extern void UiObj_HideTree(void *o);
extern u32 UiObj_CallHandler(void *o);
extern u32 Stub_ReturnZero(void *o, s32 v);

u32 ItemSelect_HandleListPanelMessage(O *o, Msg *m)
{
    switch (m->f0) {
    case 1: {
        A *a;
        Z *z;
        L l;
        s32 r7;
        void *fp;
        Q *q;
        u8 bv;
        a = (A *)m->f4;
        o->b7c = 0x15;
        o->b84 = a->b0;
        fp = a->f8;
        if (o == 0) {
            z = 0;
        } else {
            z = UiElements_BuildFromLayout(o->f24, fp, 0xd, o);
        }
        o->f1e8 = UiElement_FindById(o->f24, 0x2b)->f14;
        UiList_SetItemDrawCallback(o->f1e8, ItemSelect_DrawItemListRow);
        if (o->f1e8 != 0) o->f1e8->bb9 = -1;
        q = a->fc;
        o->f1ec = q;
        bv = q->b408;
        if (o->f1e8 != 0) o->f1e8->bbf = bv;
        *(u32 *)((u8 *)o + 0x80) = 0;
        UiElement_FindById(o->f24, 0x2a)->f8 &= ~0x400000;
        r7 = ResourceLoad_GetItemIconTexture(a->f10);
        UiImage_SetTexture(UiElement_FindById((u8 *)(o->f1e8 ? o->f1e8->f7c : 0) + 0x24, 0x10), r7);
        o->f1e4 = Mem_AllocFromHeap(5, 0x400, 5, 0);
        UiObj_SetRect(o, z->h4, z->h6, z->h8, z->ha);
        ItemSelect_SetListContents(o, a->f4);
        UiList_InitHitRects(o->f1e8, o->f98, 0xffff, 0);
        l = gItemSelectListPanelTransitionPreset;
        UiObj_ConfigureTransitions(o, &l);
        UiObj_ShowTree(o);
        break;
    }
    case 5:
        HitRects_Register(o->f98);
        o->f80_0 = 1;
        break;
    case 8:
        if (o->f80_1) {
            UiObj_HideTree(o);
            o->f80_1 = 0;
        }
        break;
    case 13:
        return UiObj_CallHandler(o->f1ec);
    case 4:
        HitRects_Unregister(o->f98);
        break;
    case 6:
        o->f80_3 = 1;
        if (o->f80_4) {
            UiObj_Destroy(o);
        }
        break;
    case 2:
        if (o->f1e4 != 0) {
            if (o->f1e4 != 0) Mem_Free(o->f1e4);
            o->f1e4 = 0;
        }
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
