#include "types.h"
typedef struct {
    u8 pad0[0x7c];
    u8 state;
    u8 pad7d[3];
    u32 f80_0 : 1;
    u32 f80_1 : 1;
    s32 f80_2 : 1;
    s32 f80_3 : 1;
    u8 pad84[0x8];
    s32 f8c;
    u8 pad90[0xc];
    s32 f9c;
} O;
extern void UiWindow_SetLoadedRequestMessageId(s32, s32);
extern void UiSequence_RequestAdvance(s32);
void MenuWidget_RequestMessageHostClose(O *o)
{
    if (o == 0) return;
    if (o->f80_2) return;
    if (o->f80_3) return;
    switch (o->state) {
    case 0:
        UiWindow_SetLoadedRequestMessageId(o->f9c, 0xffff);
        UiSequence_RequestAdvance(o->f9c);
        break;
    case 1:
        UiSequence_RequestAdvance(o->f8c);
        break;
    case 2:
        break;
    }
    o->f80_0 = 0;
    o->f80_1 = 1;
    o->f80_2 = 1;
}
