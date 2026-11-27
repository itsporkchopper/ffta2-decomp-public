#include "types.h"
#pragma opt_lifetimes off

typedef struct {
    u8 *a;
    u32 b;
    u32 c;
    s32 f0 : 1;
    s32 f1 : 1;
} Slot;

typedef struct {
    Slot s[0x90];
    u8 order[0x90];
    u8 tail[8];
} Bank;

typedef struct {
    u8 pad[0x80];
    u8 b80;
    u8 pad2[3];
    s32 f84 : 1;
} Ent;

typedef struct {
    s8 bank;
    u8 pad[7];
    Bank banks[8];
    u8 pad2[0x4cc8 - 8 - 8 * 0x998];
    Ent ents[1];
} St;

typedef struct {
    u32 w[2];
    u32 pad : 27;
    u32 f27 : 1;
} Wf;

typedef struct { u8 pad[0x7c]; u8 *sub; u8 pad2[0x84 - 0x80]; u8 *f84; u8 pad3[0x218 - 0x88]; St *st; } Obj;

extern void UiList_UpdateSelectedRowMarker(void *, u32, u32);
extern Wf *UiElement_FindById(void *, u32);
extern void UiText_SetString(void *, u32, u32);
extern u32 UiColor_Get(u32);
extern void UiText_SetColor(void *, u32);
extern void UiNumber_SetValue(void *, u32, s32);
extern void UiElement_SetDimmedWithChildren(void *, u32);
extern void UiImage_SetTexture(void *, u32);
extern void UiImage_QueueTextureUpload(void *, u32, void *, u32);
extern void UiImage_SetPaletteIndex(void *, u32);

s32 PartyMenu_UpdateBankedItemRow(Obj *o, void *h, u32 a2, u32 idx)
{
    Wf *w;
    St *st;
    Slot *e;
    s32 v;

    st = o->st;
    w = (Wf *)&st->banks[st->bank];
    e = &((Bank *)w)->s[((Bank *)w)->order[idx]];

    UiList_UpdateSelectedRowMarker(o->sub, a2, idx);
    w = UiElement_FindById(h, 0xb);
    UiText_SetString(w, e->b, 0);
    w->f27 = (e->f0 == 0);
    if (e->f1) {
        UiText_SetColor(w, UiColor_Get(0x2b));
    } else {
        UiText_SetColor(w, UiColor_Get(0));
    }
    w = UiElement_FindById(h, 8);
    UiNumber_SetValue(w, 0, ((s8 *)e->a)[2]);
    UiElement_SetDimmedWithChildren(w, (u8)(e->f0 == 0));
    w = UiElement_FindById(h, 5);
    UiNumber_SetValue(w, 0, ((s8 *)e->a)[3]);
    UiElement_SetDimmedWithChildren(w, (u8)(e->f0 == 0));
    w = UiElement_FindById(h, 0xd);
    e = (Slot *)o->sub;
    if (e == 0) {
        v = 0;
    } else {
        v = *(s16 *)((u8 *)e + 0x9e) * *(s16 *)((u8 *)e + 0xa6)
            + (*(s16 *)((u8 *)e + 0xa8) + *(s16 *)((u8 *)e + 0xa2));
    }
    st = (St *)&st->ents[idx - v];
    if (((Ent *)st)->f84) {
        UiImage_SetTexture(w, *(u32 *)(o->f84 + 0x80));
        UiImage_QueueTextureUpload(w, 0, st, 0x80);
        ((Ent *)st)->f84 = 0;
    }
    UiImage_SetPaletteIndex(w, ((Ent *)st)->b80);
    return 1;
}
