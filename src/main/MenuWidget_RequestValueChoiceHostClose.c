#include "types.h"

typedef struct {
    u8 pad[0x7c];
    u8 f7c;
    u8 pad2[3];
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
    u8 pad3[0xc - 4];
    s32 f8c;
} O;

extern void UiSequence_RequestAdvance(s32);

void MenuWidget_RequestValueChoiceHostClose(O *o)
{
    if (o == 0) return;
    if (o->b2) return;
    if (o->b3) return;
    if (o->f7c == 1) {
        UiSequence_RequestAdvance(o->f8c);
    }
    o->b0 = 0;
    o->b1 = 1;
    o->b2 = 1;
}
