#include "types.h"

typedef struct Src { u8 pad[5]; u8 n; struct { u16 v; u8 b; u8 c; } e[4]; } Src;
typedef struct Dst { u16 a; u16 b; u8 c; u8 d; } Dst;
typedef struct Ent { u32 pad[2]; u32 pad2 : 22; u32 f : 1; } Ent;

extern u8 data_ov007_02142868[];
extern u8 data_ov007_02142870[];
extern u32 MenuWidget_IsEntryFlagSet(u32 a);
extern u8 *SystemData_GetMenuEntryDefinition(u32 a);
extern Ent *UiElement_FindById(u8 *p, u32 n);
extern void UiText_SetMessage(Ent *e, u32 a, u32 b);
extern void UiElement_SetVisibleWithChildren(Ent *e, u32 a);
extern void UiNumber_SetValue(Ent *e, u32 a, u32 b);
extern u32 MenuWidget_GetEntryDisplayVariant(u32 a);
extern void UiImage_SetTextureRectIndex(Ent *e, u32 a);
extern void UiImage_SetPaletteIndex(Ent *e, u32 a);
extern void MenuWidget_GetEntryResultValues(u32 a, u8 *b, u32 c);
extern void UiList_ConfigureGrid(u32 a, s32 b, u32 c, u32 d);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
void MenuWidget_PopulateItemIconTextList(u8 *p, u32 id)
{
    u8 buf[0x20];
    u32 on = 1;
    u32 r5;
    u32 a6 = 0;
    Ent *e;
    Ent *e2;
    Dst *dd;
    s32 i;

    *(u16 *)(p + 0x84) = id;
    if (id == 0xffff) {
        on = 0;
    } else {
        a6 = MenuWidget_IsEntryFlagSet(id);
    }
    r5 = (u32)SystemData_GetMenuEntryDefinition(id);
    e = UiElement_FindById(p + 0x24, 0xf);
    e->f = on;
    if (on) {
        UiText_SetMessage(e, (u16)(id + 0x1770), 0);
    }
    e = UiElement_FindById(p + 0x24, 0x14);
    e->f = on;
    e2 = UiElement_FindById(p + 0x24, 0x11);
    UiElement_SetVisibleWithChildren(e2, (u8)on);
    if (on) {
        UiNumber_SetValue(e2, 0, ((u8 *)r5)[2]);
    }
    e2 = UiElement_FindById(p + 0x24, 0x10);
    r5 = MenuWidget_GetEntryDisplayVariant(id);
    on = (r5 == 0) ? 0 : (on = 0, 1);
    e2->f = on;
    if (on) {
        UiImage_SetTextureRectIndex(e2, data_ov007_02142868[(u32)r5]);
        UiImage_SetPaletteIndex(e2, data_ov007_02142870[(u32)r5]);
    }
    e = UiElement_FindById(p + 0x24, 0x19);
    e->f = (on && a6 != 0);
    e = UiElement_FindById(p + 0x24, 9);
    e->f = 0;
    p[0x86] = 0;
    if (on) {
        MenuWidget_GetEntryResultValues(*(u16 *)(p + 0x84), buf, 0);
        i = 0;
        goto cond;
    body:
        dd = (Dst *)(p + 0x88);
        {
            Dst *q = (Dst *)((u8 *)dd + p[0x86] * 6);
            a6 = *(u16 *)(buf + 6 + i * 4);
            q->a = a6 + 0x2af8;
            a6 = *(u16 *)(buf + 6 + i * 4);
            q->b = a6;
            q->c = 1;
            e2 = (Ent *)(buf + 8);
            q->d = ((u8 *)e2)[i * 4];
            i++;
            p[0x86] = p[0x86] + 1;
        }
    cond:
        if (i < buf[5]) goto body;
    }
    UiList_ConfigureGrid(*(u32 *)(p + 0xac), *(s16 *)(*(u8 **)(p + 0xac) + 0x9e), p[0x86], 0);
}
