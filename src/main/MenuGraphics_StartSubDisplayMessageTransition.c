#include "types.h"
extern struct { s16 f0; s16 f2; u32 pad[4]; s32 f14; u32 pad2[4]; s32 f28; } data_02130174;
extern void Bg_SetSubScroll(s32, s32, s32);
extern void MenuGraphics_CreateSubDisplayMessageText(s32, u32);
void MenuGraphics_StartSubDisplayMessageTransition(u32 a)
{
    s32 r = 1;
    if (data_02130174.f28 != 0) {
        MenuGraphics_CreateSubDisplayMessageText(r, a);
        return;
    }
    if (data_02130174.f14 != 0xc) {
        data_02130174.f14 = 1;
        r = 2;
        Bg_SetSubScroll(r, 0x100, 0xc0);
    }
    data_02130174.f0 = 0;
    data_02130174.f2 = -0x20;
    MenuGraphics_CreateSubDisplayMessageText(r, 0);
}
