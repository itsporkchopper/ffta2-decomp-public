#include "types.h"

typedef struct Cfg { u8 pad[4]; s16 f4; s16 f6; u16 f8; u16 fa; } Cfg;
typedef struct Obj {
    u8 pad0[0x1c];
    s16 f1c;
    s16 f1e;
    u16 f20;
    u16 f22;
    u8 pad24[0x7c - 0x24];
    u8 f7c;
    u8 pad7d[3];
    u32 f80_0 : 1;
    s32 f80_1 : 1;
    u32 f80_2 : 1;
    u32 f80_3 : 1;
    s32 f80_4 : 1;
} Obj;

typedef struct Arr { u16 h[8]; } Arr;

extern u8 gMenuWidgetResourceSource;
extern Arr gMenuWidgetNumberRowTransitionStorage;
extern void *MenuWidget_GetTimedEntryFlowLayoutResource(void);
extern void *MenuWidget_GetGridContentFlowLayoutResource(void);
extern void *ClanPub_GetResource(void);
extern void *UiElements_BuildFromLayout(void *a, void *b, u32 c, void *d);
extern void HitRects_Init(void *a);
extern void UiObj_SetRect(void *o, s32 a, s32 b, u32 c, u32 d);
extern void HitRects_Add(void *a, void *b, u32 c);
extern void UiObj_ConfigureTransitions(void *o, void *a);
extern void UiObj_SetDrawPriority(void *o, u32 a);
extern void UiObj_ShowTree(void *o);
extern void HitRects_SetEnabled(void *a, u32 b);
extern void HitRects_Register(void *a);
extern void HitRects_Unregister(void *a);
extern void UiObj_HideTree(void *o);
extern void UiObj_Destroy(void *o);
extern void *UiElement_FindById(void *a, u32 b);
extern void UiNumber_UpdateDigitImages(void *, u32, u32, u32, u32);
extern void MenuWidget_SetNumberRowValue(void *, u32);
extern void MenuWidget_UpdateNumberRowImage(void *, u32);
extern u32 Stub_ReturnZero(void *o, u32 a);

u32 MenuWidget_HandleNumberRowMessage(Obj *o, u32 *ev)
{
    switch (ev[0]) {
    case 1: {
        Cfg *c;
        u8 *d = (u8 *)ev[1];
        void *v;
        s32 box[4];
        Arr arr;
        o->f7c = 7;
        switch (gMenuWidgetResourceSource) {
        case 0:
            v = MenuWidget_GetTimedEntryFlowLayoutResource();
            break;
        case 1:
            v = MenuWidget_GetGridContentFlowLayoutResource();
            break;
        case 2:
            v = ClanPub_GetResource();
            break;
        default:
            v = 0;
            break;
        }
        if (o == 0) c = 0;
        else c = UiElements_BuildFromLayout((u8 *)o + 0x24, v, 5, o);
        *(u32 *)((u8 *)o + 0x80) = 0;
        ((u8 *)o)[0x85] = d[1];
        ((u8 *)o)[0x84] = d[0];
        UiNumber_UpdateDigitImages(UiElement_FindById((u8 *)o + 0x24, 6), 0xc, 1, 0, ((u8 *)o)[0x84]);
        MenuWidget_SetNumberRowValue(o, ((u8 *)o)[0x84]);
        MenuWidget_UpdateNumberRowImage(o, ((u8 *)o)[0x85]);
        UiObj_SetRect(o, c->f4, c->f6, c->f8, c->fa);
        HitRects_Init((u8 *)o + 0x88);
        box[0] = o->f1c;
        box[1] = o->f1e;
        box[2] = o->f1c + o->f20;
        box[3] = o->f1e + o->f22;
        HitRects_Add((u8 *)o + 0x88, box, 8);
        arr = gMenuWidgetNumberRowTransitionStorage;
        UiObj_ConfigureTransitions(o, &arr);
        UiObj_SetDrawPriority(o, 0x62);
        UiObj_ShowTree(o);
        break;
    }
    case 5:
        HitRects_SetEnabled((u8 *)o + 0x88, 1);
        HitRects_Register((u8 *)o + 0x88);
        o->f80_0 = 1;
        break;
    case 8:
        if (o->f80_1) {
            UiObj_HideTree(o);
            o->f80_1 = 0;
        }
        break;
    case 4:
        HitRects_SetEnabled((u8 *)o + 0x88, 0);
        HitRects_Unregister((u8 *)o + 0x88);
        break;
    case 6:
        o->f80_3 = 1;
        if (o->f80_4) {
            UiObj_Destroy(o);
        }
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
