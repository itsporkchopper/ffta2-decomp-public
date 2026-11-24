#include "types.h"

extern char abs_0000000c[];
extern s32 data_02132e58;
extern void Overlay_LoadSlot(s32);
extern void NameEntry_Start(s32);

void func_02113398(s32 a)
{
    if (a == 1) {
        data_02132e58 = 1;
        Overlay_LoadSlot((s32)abs_0000000c);
    }
    NameEntry_Start(a);
}
