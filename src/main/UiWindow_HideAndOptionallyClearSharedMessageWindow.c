#include "types.h"

typedef struct Obj {
    u8 pad0[0x98];
    s32 f98_0 : 1;
    s32 f98_1 : 1;
    s32 f98_2 : 1;
    s32 f98_3 : 1;
    s32 f98_4 : 1;
    s32 f98_5 : 1;
    s32 f98_6 : 1;
    s32 f98_7 : 1;
    s32 f9c;
} Obj;

extern void UiObj_SetVisible(Obj *o, s32 a);
extern void UiObj_HideTree(Obj *o);
extern void UiWindow_ClearFaceAndText(Obj *o);

void UiWindow_HideAndOptionallyClearSharedMessageWindow(Obj *o, s32 flag)
{
    if (o == 0) return;
    if (o->f98_7 != 0) return;
    o->f9c = 0;
    if (flag != 0) {
        UiObj_SetVisible(o, 0);
        UiObj_HideTree(o);
        UiWindow_ClearFaceAndText(o);
        o->f98_7 = 1;
        return;
    }
    UiObj_HideTree(o);
}
