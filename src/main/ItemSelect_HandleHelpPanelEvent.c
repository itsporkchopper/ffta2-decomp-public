#include "types.h"

typedef struct { u16 a, b; } Pt;

typedef struct { Pt p[4]; } L;

typedef struct {
    u8 pad[0x24];
    u8 f24[0x58];
    u8 b7c;
    u8 pad7d[3];
    u32 f80_0 : 1;
    s32 f80_1 : 1;
    u32 f80_2 : 1;
    u32 f80_3 : 1;
    s32 f80_4 : 1;
} O;

typedef struct {
    u32 f0;
    u32 f4;
} Msg;

typedef struct {
    u16 h0;
    u16 pad;
    void *f4;
} A;

typedef struct {
    u8 pad[4];
    s16 h4;
    s16 h6;
    u16 h8;
    u16 ha;
} Z;

extern const L gItemSelectHelpPanelTransitionStorage;

extern Z *UiElements_BuildFromLayout(void *a, void *b, s32 c, void *d);
extern void ItemSelect_SetItemHelp(void *o, u32 v);
extern void UiObj_SetRect(void *o, s16 a, s16 b, s32 c, u16 d);
extern void UiObj_ConfigureTransitions(void *o, void *p);
extern void UiObj_ShowTree(void *o);
extern void UiObj_Destroy(void *o);
extern void UiObj_HideTree(void *o);
extern u32 Stub_ReturnZero(void *o, s32 v);

u32 ItemSelect_HandleHelpPanelEvent(O *o, Msg *m)
{
    switch (m->f0) {
    case 1: {
        A *a;
        Z *z;
        L l;
        void *fp;
        a = (A *)m->f4;
        o->b7c = 0x16;
        fp = a->f4;
        if (o == 0) {
            z = 0;
        } else {
            z = UiElements_BuildFromLayout(o->f24, fp, 0x14, o);
        }
        *(u32 *)((u8 *)o + 0x80) = 0;
        ItemSelect_SetItemHelp(o, a->h0);
        UiObj_SetRect(o, z->h4, z->h6, z->h8, z->ha);
        l = gItemSelectHelpPanelTransitionStorage;
        UiObj_ConfigureTransitions(o, &l);
        UiObj_ShowTree(o);
        break;
    }
    case 5:
        o->f80_0 = 1;
        break;
    case 8:
        if (o->f80_1) {
            UiObj_HideTree(o);
            o->f80_1 = 0;
        }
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
