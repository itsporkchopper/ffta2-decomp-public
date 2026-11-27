#include "types.h"
extern struct { s16 f0; s16 f2; u32 pad[4]; s32 f14; } data_02130174;
extern void Bg_SetSubScroll(s32, s32, s32);
extern void MenuGraphics_CreateUpperSubDisplayText(s32, u32);
extern void MenuGraphics_UploadUpperSubDisplayTextTilemap(void);
void MenuGraphics_StartUpperSubDisplayTextTransition(u32 a)
{
    s32 r = 1;
    if (data_02130174.f14 != 0xc) {
        r = 2;
        data_02130174.f14 = r;
        Bg_SetSubScroll(r, 0x100, 0xc0);
    }
    data_02130174.f0 = 0x28;
    data_02130174.f2 = 0;
    MenuGraphics_CreateUpperSubDisplayText(r, a);
    if (data_02130174.f14 == 0xc) {
        MenuGraphics_UploadUpperSubDisplayTextTilemap();
    }
}
