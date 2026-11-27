#include "types.h"

typedef struct Obj {
    u8 pad0[0x24];
    u8 f24[0x58];
    s32 f7c;
    u8 pad80;
    u8 f81;
    u16 f82;
    u8 pad84[3];
    u8 f87;
    s32 f88_0 : 17;
    s32 f88_17 : 1;
    s32 f88_18 : 1;
    s32 f88_19 : 1;
    s32 f88_20 : 1;
} Obj;

extern const u8 gUiTextPanelSpecialMessageStringStorage[];

extern void *UiElement_FindById(void *p, s32 n);
extern void UiText_SetString(void *p, const void *t, s32 z);
extern void UiText_SetMessage(void *p, u32 a, s32 z);
extern void UiTextPanel_PositionForMessage(Obj *o, s32 a, void *p);
extern void UiImage_SetPaletteIndex(void *p, s32 v);
extern void UiTextPanel_SetNormalBrightness(Obj *o, s32 v);
extern void UiObj_ShowTree(Obj *o);

s32 UiTextPanel_AssignMessageAndShow(Obj *o, s32 a1, u8 a2, u32 a3)
{
    void *h;

    if (o == 0) return 0;
    o->f7c = a1;
    o->f81 = a2;
    o->f82 = a3;
    o->f88_20 = 0;
    if (a3 == 0x23dd) o->f88_20 = 1;
    h = UiElement_FindById(o->f24, 2);
    if ((u16)(a3 + 0x22 + 0xdc00) <= 1) {
        UiText_SetString(h, gUiTextPanelSpecialMessageStringStorage, 0);
    } else {
        UiText_SetMessage(h, a3, 0);
    }
    UiTextPanel_PositionForMessage(o, a2, h);
    if (a3 == 0x23ca || a3 == 0x2339) {
        o->f87 = 4;
    } else {
        o->f87 = 0;
    }
    UiImage_SetPaletteIndex(UiElement_FindById(o->f24, 0), o->f87);
    UiImage_SetPaletteIndex(UiElement_FindById(o->f24, 1), o->f87);
    o->f88_17 = 0;
    UiTextPanel_SetNormalBrightness(o, 1);
    UiObj_ShowTree(o);
    return 1;
}
