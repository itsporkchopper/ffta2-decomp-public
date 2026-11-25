#include "types.h"

typedef struct Obj {
    u8 pad0[0x88];
    s32 f88_0 : 16;
    s32 f88_16 : 1;
    s32 f88_17 : 1;
    s32 f88_18 : 1;
} Obj;

extern void UiObj_SetVisible(Obj *o, s32 a);
extern void UiObj_HideTree(Obj *o);
extern void UiTextPanel_ClearText(Obj *o);

void UiTextPanel_Hide(Obj *o, s32 flag)
{
    if (o == 0) return;
    if (o->f88_17 != 0) return;
    if (flag != 0) {
        UiObj_SetVisible(o, 0);
        UiObj_HideTree(o);
        UiTextPanel_ClearText(o);
        o->f88_17 = 1;
        o->f88_18 = 0;
    } else {
        UiObj_HideTree(o);
    }
    o->f88_16 = 0;
}
