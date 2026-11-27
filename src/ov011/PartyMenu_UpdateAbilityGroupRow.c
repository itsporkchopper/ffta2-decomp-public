#include "types.h"

typedef struct {
    u32 w0;
    u16 h4;
    u16 h6;
    u32 id : 16;
    u32 pct : 8;
    s32 f24 : 1;
    s32 f25 : 1;
    s32 f26 : 1;
    s32 f27 : 1;
    u32 rest : 4;
} Item;

typedef struct {
    u32 w0;
    u32 w4;
    u32 pad0 : 22;
    u32 f22 : 1;
    u32 pad1 : 3;
    u32 f26 : 1;
    u32 f27 : 1;
} Sub;

typedef struct {
    u8 pad0[0x7c];
    void *o;
    u8 pad80[0x218 - 0x80];
    Item *p218;
} Self;

extern void UiList_UpdateSelectedRowMarker(void *, s32, s32);
extern Sub *UiElement_FindById(void *, s32);
extern void UiText_SetString(void *, u32, s32);
extern s32 UiColor_Get(s32);
extern void UiText_SetColor(void *, s32);
extern void UiElement_SetVisibleWithChildren(void *, s32);
extern void UiElement_SetAssociatedImageWidthPercent(void *, s32);

s32 PartyMenu_UpdateAbilityGroupRow(Self *self, void *cont, s32 a, s32 idx) {
    Item *it = &self->p218[idx];
    Sub *p;
    s32 flag;
    flag = it->f26;
    if (it->f24) {
        flag = 0;
    }
    UiList_UpdateSelectedRowMarker(self->o, a, idx);
    p = UiElement_FindById(cont, 5);
    UiText_SetString(p, it->w0, 0);
    if (!it->f25 && !it->f27) {
        p->f27 = 1;
    } else {
        p->f27 = 0;
    }
    if (!it->f25 && it->f27) {
        UiText_SetColor(p, UiColor_Get(0x2a));
    } else {
        UiText_SetColor(p, UiColor_Get(0));
    }
    p = UiElement_FindById(cont, 8);
    UiElement_SetVisibleWithChildren(p, (u8)flag);
    if (flag != 0) {
        UiElement_SetAssociatedImageWidthPercent(p, it->pct);
    }
    p = UiElement_FindById(cont, 0xd);
    p->f22 = it->f24;
    UiElement_SetVisibleWithChildren(UiElement_FindById(cont, 0xe), 0);
    return 1;
}
