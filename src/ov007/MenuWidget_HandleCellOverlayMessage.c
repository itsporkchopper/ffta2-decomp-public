#include "types.h"

typedef struct Fl { s32 f0 : 1; s32 f1 : 1; s32 f2 : 1; s32 f3 : 1; s32 f4 : 1; } Fl;
typedef struct Cfg { u8 pad[4]; s16 a; s16 b; u16 c; u16 d; } Cfg;

extern Cfg *UiElements_BuildFromLayout(u8 *p, u32 a, u32 b, u8 *c);
extern void UiObj_SetRect(u8 *p, s32 a, s32 b, u32 c, u32 d);
extern void UiObj_ShowTree(u8 *p);
extern void UiObj_Destroy(u8 *p);
extern void UiObj_HideTree(u8 *p);
extern s32 Stub_ReturnZero(u8 *p, u32 v);
extern void MenuWidget_StepCellOverlayPosition(u8 *p);

s32 MenuWidget_HandleCellOverlayMessage(u8 *p, u32 *m)
{
    Fl *fl = (Fl *)(p + 0x80);
    switch (m[0]) {
    case 1: {
        u32 *ip = (u32 *)m[1];
        u32 id;
        Cfg *c;
        p[0x7c] = 0x10;
        id = *ip;
        if (p == 0) {
            c = 0;
        } else {
            c = UiElements_BuildFromLayout(p + 0x24, id, 9, p);
        }
        *(u32 *)(p + 0x80) = 0;
        UiObj_SetRect(p, c->a, c->b, c->c, c->d);
        UiObj_ShowTree(p);
        if (p != 0) {
            *(u32 *)(p + 0x70) = 0xa7f8;
        }
        break;
    }
    case 5:
        fl->f0 = 1;
        break;
    case 8:
        MenuWidget_StepCellOverlayPosition(p);
        if (fl->f1) {
            UiObj_HideTree(p);
            fl->f1 = 0;
        }
        break;
    case 6:
        fl->f3 = 1;
        if (fl->f4) {
            UiObj_Destroy(p);
        }
        break;
    default:
        return Stub_ReturnZero(p, 0);
    }
    return 0;
}
