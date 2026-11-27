#include "types.h"

typedef struct {
    u32 pad : 22;
    u32 f : 1;
} B8;

typedef struct {
    u8 pad[8];
    u32 f8_pad : 22;
    u32 b22 : 1;
    u32 f8_pad2 : 4;
    u32 b27 : 1;
} E;

typedef struct {
    u8 pad[0x9e];
    s16 h9e;
    u8 pad2[2];
    s16 ha2;
    s16 ha4;
    s16 ha6;
    s16 ha8;
} A;

typedef struct {
    u8 pad[0x90];
    u16 *f90;
    u8 *f94;
    u8 pad2[0x1e4 - 0x98];
    u8 *f1e4;
    A *f1e8;
} O;

typedef struct { u8 pad[5]; u8 b5; } R;

typedef struct { u32 a, b, c; } Row;
typedef struct { Row r[4]; } Tab;

extern const Tab gItemSelectRowIndicatorVisibilityFlags;

extern R *SystemData_GetExtendedItemRecord(u32 a);
extern E *UiElement_FindById(void *p, u32 id);
extern u32 ItemIcon_CopyTextureAndGetPaletteIndex(void *a, u32 b);
extern void UiImage_QueueTextureUpload(void *p, s32 a, void *b, s32 c);
extern void UiImage_SetPaletteIndex(void *p, s32 v);
extern void UiText_SetMessage(void *p, u32 v, u32 z);
extern s32 Inventory_GetOwnedCount(u32 id);
extern void UiNumber_SetValue(void *p, s32 a, s32 b);
extern void UiElement_SetVisibleWithChildren(void *p, s32 v);

u32 ItemSelect_DrawItemListRow(O *o, void *sub, s32 unused, u32 idx)
{
    Tab t = gItemSelectRowIndicatorVisibilityFlags;
    u32 id = o->f90[idx];
    s32 z = 0;
    u32 fl = o->f94[idx];
    s32 a = 0;
    R *p;
    s32 k;
    s32 i1;
    s32 i2;
    void *addr;
    E *e;
    u32 r;

    p = SystemData_GetExtendedItemRecord(id);
    if (p == 0) return z;
    if (fl & 1) a = 1;
    UiElement_FindById(sub, 0x2c)->b22 = (fl & 2) != 0;
    if (o->f1e8 == 0) {
        i1 = 0;
    } else {
        i1 = o->f1e8->h9e * o->f1e8->ha6 + (o->f1e8->ha8 + o->f1e8->ha2);
    }
    addr = o->f1e4 + ((idx - i1) << 7);
    r = ItemIcon_CopyTextureAndGetPaletteIndex(addr, id) & 0xff;
    e = UiElement_FindById(sub, 0x10);
    UiImage_QueueTextureUpload(e, 0, addr, 0x80);
    UiImage_SetPaletteIndex(e, r);
    e = UiElement_FindById(sub, 4);
    UiText_SetMessage(e, (u16)(id + 0x2af8), 0);
    e->b27 = a;
    r = Inventory_GetOwnedCount(id);
    UiNumber_SetValue(UiElement_FindById(sub, 5), 0, r);
    k = (s32)p->b5 >= 2 ? (s32)p->b5 - 2 : 0;
    e = UiElement_FindById(sub, 9);
    e->b22 = t.r[k].a;
    e = UiElement_FindById(sub, 10);
    e->b22 = t.r[k].b;
    e = UiElement_FindById(sub, 11);
    e->b22 = t.r[k].c;
    if (o->f1e8 == 0) {
        i2 = 0;
    } else {
        i2 = o->f1e8->h9e * (o->f1e8->ha6 + o->f1e8->ha4) + (o->f1e8->ha8 + o->f1e8->ha2);
    }
    if (idx == i2) z = 1;
    e = UiElement_FindById(sub, 0xd);
    { u32 f; switch (z) { default: f = 0; break; case 0: f = 1; } e->b22 = f; }
    UiElement_FindById(sub, 0xe)->b22 = z;
    UiElement_FindById(sub, 1)->b22 = z;
    UiElement_FindById(sub, 2)->b22 = z;
    UiElement_FindById(sub, 3)->b22 = z;
    UiElement_SetVisibleWithChildren(UiElement_FindById(sub, 0x11), 0);
    UiElement_SetVisibleWithChildren(UiElement_FindById(sub, 0x17), 0);
    return 1;
}
