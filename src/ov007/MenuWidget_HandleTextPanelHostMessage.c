#include "types.h"

typedef struct Fl { s32 f0 : 1; s32 f1 : 1; s32 f2 : 1; s32 f3 : 1; s32 f4 : 1; s32 f5 : 1; } Fl;
typedef struct Arg { u16 a; u16 pad; u32 b; } Arg;
typedef struct Tbl { u16 v[8]; } Tbl;

extern Tbl gMenuWidgetTextPanelHostTransitionStorage;
extern void UiTextPanel_Show(u32 a, u32 b, u32 c, u32 d);
extern void UiTextPanel_HideById(u32 a);
extern void MenuWidget_SetTextPanelHostMessage(u8 *p, u32 v);
extern void MenuWidget_SetTextPanelHostVisibility(u8 *p, u32 v);
extern void UiObj_ConfigureTransitions(u8 *p, Tbl *t);
extern void UiObj_ShowTree(u8 *p);
extern void UiObj_Destroy(u8 *p);
extern void UiObj_HideTree(u8 *p);
extern s32 Stub_ReturnZero(u8 *p, u32 v);

s32 MenuWidget_HandleTextPanelHostMessage(u8 *p, u32 *m)
{
    Fl *fl = (Fl *)(p + 0x80);
    switch (m[0]) {
    case 1: {
        Arg *a = (Arg *)m[1];
        Tbl t;
        p[0x7c] = 0x11;
        *(u32 *)(p + 0x80) = 0;
        UiTextPanel_Show(0, 0x70, 0x233b, 0);
        MenuWidget_SetTextPanelHostMessage(p, a->a);
        MenuWidget_SetTextPanelHostVisibility(p, a->b);
        t = gMenuWidgetTextPanelHostTransitionStorage;
        UiObj_ConfigureTransitions(p, &t);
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
            if (fl->f5) {
                Fl *g = (Fl *)(p + 0x80);
                g->f3 = 1;
                if (g->f4) {
                    UiObj_Destroy(p);
                }
            }
        }
        break;
    case 4:
        UiTextPanel_HideById(0x70);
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
