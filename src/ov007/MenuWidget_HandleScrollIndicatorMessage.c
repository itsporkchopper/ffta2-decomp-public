#include "types.h"

typedef struct Fl { s32 f0 : 1; s32 f1 : 1; s32 f2 : 1; s32 f3 : 1; s32 f4 : 1; } Fl;
typedef struct Cfg { u8 pad[4]; s16 a; s16 b; u16 c; u16 d; } Cfg;
typedef struct Ent { u32 pad[2]; u32 pad2 : 22; u32 f : 1; } Ent;

extern Cfg *UiElements_BuildFromLayout(u8 *p, u32 a, u32 b, u8 *c);
extern Ent *UiElement_FindById(u8 *p, u32 n);
extern void UiObj_SetRect(u8 *p, s32 a, s32 b, u32 c, u32 d);
extern void UiObj_ShowTree(u8 *p);
extern void UiObj_Destroy(u8 *p);
extern void UiObj_HideTree(u8 *p);
extern s32 Stub_ReturnZero(u8 *p, u32 v);
extern u16 gMenuWidgetLayout6HiddenElementIds[];

#pragma opt_strength_reduction off
s32 MenuWidget_HandleScrollIndicatorMessage(u8 *p, u32 *m)
{
    Fl *fl = (Fl *)(p + 0x80);
    switch (m[0]) {
    case 1: {
        u32 *ip = (u32 *)m[1];
        u32 id;
        u16 *t;
        u32 i;
        Cfg *c;
        p[0x7c] = 0xb;
        id = *ip;
        if (p == 0) {
            c = 0;
        } else {
            c = UiElements_BuildFromLayout(p + 0x24, id, 6, p);
        }
        i = 0;
        t = gMenuWidgetLayout6HiddenElementIds;
        goto cond;
    body:
        UiElement_FindById(p + 0x24, t[i])->f = 0;
        i++;
    cond:
        if (i < 4) goto body;
        *(u32 *)(p + 0x80) = 0;
        UiObj_SetRect(p, c->a, c->b, c->c, c->d);
        UiObj_ShowTree(p);
        break;
    }
    case 5:
        fl->f0 = 1;
        break;
    case 8:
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
