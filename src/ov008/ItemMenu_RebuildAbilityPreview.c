#include "types.h"

typedef struct {
    u32 f0;
    u16 f4;
    u8 b6;
    u8 b7;
    u8 b8;
    u8 b9;
    u8 b10;
    u8 b11;
} T;


typedef struct {
    u32 f0;
    u16 f4;
    u16 pad;
    u32 lo : 8;
    u32 mid : 10;
    u32 b18 : 1;
} D;

typedef struct {
    u8 pad[0x200];
    u8 f200 : 8;
    u8 pad1[3];
    u32 flag0 : 1;
} B;

typedef struct {
    u8 pad[0x80];
    u8 f80 : 8;
    u8 pad1[7];
    B b[3];
    u8 pad2[0x6a0 - 0x88 - 3 * 0x208];
    T t[16];
} A;

typedef struct X X;
struct X {
    u8 pad[0x7c - 0];
    u8 *f7c;
    u8 pad0[0x9e - 0x80];
    s16 f9e;
    u8 pad1[0xc4 - 0xa0];
    u32 flags;
};


typedef struct {
    u8 pad[0x7c];
    void *f7c;
    A *f80;
    u32 f84;
} Y;

typedef struct {
    s16 f1c;
    u16 pad;
} Z;

typedef struct {
    u8 pad0[0x1c];
    s16 f1c;
    u16 pad1;
    u16 f20;
    u16 f22;
    u8 f24[0x7c - 0x24];
    X *f7c;
    A *f80;
    u32 f84;
    u8 f88[0x8c - 0x88];
    u8 f8c[0x1d0 - 0x8c];
    u16 f1d0;
    u8 pad2[6 - 2];
    s8 f1d6;
} O;

extern void *Mem_AllocFromHeap();
extern void MI_CpuFill8();
extern u32 Msg_GetString();
extern u32 ItemIcon_CopyTextureAndGetPaletteIndex();
extern s32 ItemAbility_BuildLearningRows();
extern void JobLabel_CopyTexture();
extern void UiList_ConfigureGrid();
extern void UiElements_SetTextBufferSlotBlockCount();
extern void UiElements_RebuildTextBuffers();
extern s32 UiTextPanel_GetStateById();
extern void UiTextPanel_Show();
extern u8 *UiElement_FindById();
extern void UiImage_SetTexture();
extern void UiImage_QueueTextureUpload();
extern void UiImage_SetPaletteIndex();
extern void UiText_SetString();
extern s32 UiTextPanel_GetMinimumGroupY();
extern void UiObj_SetRect();
extern void UiList_InitHitRects();

#pragma opt_strength_reduction off
#pragma opt_common_subs off
void ItemMenu_RebuildAbilityPreview(O *o)
{
    A *a;
    T *t;
    D *d;
    B *b;
    s32 i;
    s32 n;
    s32 m;

    o->f80 = Mem_AllocFromHeap(5, 0x6f4, 2, 0);
    MI_CpuFill8(o->f80, 0, 0x6f4);
    a = o->f80;
    t = a->t;
    t->f4 = o->f1d0;
    t->f0 = Msg_GetString((u16)(t->f4 + 0x2af8), 0, 0);
    a->f80 = ItemIcon_CopyTextureAndGetPaletteIndex(a, t->f4);
    n = ItemAbility_BuildLearningRows(0, t->f4, 3, &a->t[4]);
    d = (D *)&a->t[1];
    i = 0;
    goto cond;
body:
    {
        m = i * 12;
        d->f4 = *(u16 *)((u8 *)a + m + 0x6d4);
        d->f0 = Msg_GetString((u16)(d->f4 + 0x3b8 + 0x800), 0, 0);
        d->lo = *((u8 *)a + m + 0x6da);
        b = &a->b[i];
        b->flag0 = 1;
        b->f200 = 0;
        MI_CpuFill8(b, 0, 0x200);
        if (*((u8 *)a + m + 0x6d7) == 0) {
            d->b18 = 1;
            JobLabel_CopyTexture(b, *((u8 *)a + m + 0x6d9));
        }
        i++;
        d++;
    }
cond:
    if (i < n) goto body;
    UiList_ConfigureGrid(o->f7c, o->f7c->f9e, (s16)n, 0);
    n = (s32)(o->f7c ? o->f7c->f7c : 0);
    if (n != 0) UiElements_SetTextBufferSlotBlockCount((u8 *)n + 0x24, 0x18);
    n = (s32)(o->f7c ? o->f7c->f7c : 0);
    if (n != 0) UiElements_RebuildTextBuffers((u8 *)n + 0x24);
    if (UiTextPanel_GetStateById(0x48) != 4) {
        UiTextPanel_Show(0, 0x48, 0x233b, 0);
    }
    d = (D *)UiElement_FindById(o->f24, 0x13);
    UiImage_SetTexture(d, o->f84);
    UiImage_QueueTextureUpload(d, 0, a, 0x80);
    UiImage_SetPaletteIndex(d, a->f80);
    d = (D *)UiElement_FindById(o->f24, 0x14);
    UiText_SetString(d, a->t[0].f0, 0);
    i = o->f22;
    UiObj_SetRect(o, o->f1c, (s16)(UiTextPanel_GetMinimumGroupY(0) - i - 1), o->f20, i);
    UiList_InitHitRects(o->f7c, o->f8c, 0xffff, 0);
    if (o->f7c != 0) o->f7c->flags |= 0x400;
    if (o->f7c != 0) o->f7c->flags &= ~0x20;
    o->f1d6 = 6;
}
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
