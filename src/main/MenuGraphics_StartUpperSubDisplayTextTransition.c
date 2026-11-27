#include "types.h"
extern struct { s16 f0; s16 f2; u32 pad[4]; s32 f14; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern void Bg_SetSubScroll(s32, s32, s32);
extern void MenuGraphics_CreateUpperSubDisplayText(s32, u32);
extern void MenuGraphics_UploadUpperSubDisplayTextTilemap(void);
void MenuGraphics_StartUpperSubDisplayTextTransition(u32 a)
{
    s32 r = 1;
    if (gMenuGraphicsSubDisplayTransitionOffsetX.f14 != 0xc) {
        r = 2;
        gMenuGraphicsSubDisplayTransitionOffsetX.f14 = r;
        Bg_SetSubScroll(r, 0x100, 0xc0);
    }
    gMenuGraphicsSubDisplayTransitionOffsetX.f0 = 0x28;
    gMenuGraphicsSubDisplayTransitionOffsetX.f2 = 0;
    MenuGraphics_CreateUpperSubDisplayText(r, a);
    if (gMenuGraphicsSubDisplayTransitionOffsetX.f14 == 0xc) {
        MenuGraphics_UploadUpperSubDisplayTextTilemap();
    }
}
