#include "types.h"

typedef struct {
    u8 p0[0x78];
    u32 f78_0 : 7;
    u32 f78_7 : 1;
    u32 f78_r : 24;
    u8 p1[0x27];
    u8 fa3;
    s32 fa4;
    u32 fa8_0 : 4;
    s32 fa8_4 : 1;
    u32 fa8_5 : 1;
    u32 fa8_6 : 1;
    u32 fa8_r : 25;
} O;

extern void UiObj_HideTree(O *o);
extern void Obj_RequestCloseIfNeeded(s32 h);
extern void UiWindow_FinalizeMessageRequest(O *o);

void UiWindow_BeginMessageRequestClose(O *o)
{
    if (o == 0) {
        return;
    }
    UiObj_HideTree(o);
    if (o->fa8_4) {
        Obj_RequestCloseIfNeeded(*(s32 *)((u8 *)o + 0xdc));
        UiWindow_FinalizeMessageRequest(o);
        o->fa8_4 = 0;
    }
    o->fa8_5 = 0;
    o->fa3 = 3;
}
