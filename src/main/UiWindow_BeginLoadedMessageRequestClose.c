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
    s32 fa8_7 : 1;
    u32 fa8_r : 24;
    void *fac;
    u32 fb0;
    u16 fb4;
    u8 pb6[2];
    u8 fb8[0xc];
    u8 fc4[0x18];
    s32 fdc;
    void *fe0;
} O;

extern void UiObj_HideTree(O *o);
extern void UiWindow_SetLoadedRequestMessageId(O *o, u32 v);
extern void Obj_RequestCloseIfNeeded(s32 h);
extern void UiWindow_FinalizeLoadedMessageRequest(O *o);

void UiWindow_BeginLoadedMessageRequestClose(O *o)
{
    if (o == 0) {
        return;
    }
    UiObj_HideTree(o);
    UiWindow_SetLoadedRequestMessageId(o, 0xffff);
    if (o->fa8_4) {
        Obj_RequestCloseIfNeeded(o->fdc);
        UiWindow_FinalizeLoadedMessageRequest(o);
        o->fa8_4 = 0;
    }
    o->fa8_5 = 0;
    o->fa3 = 3;
}
