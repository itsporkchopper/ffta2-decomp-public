#include "types.h"
extern s32 MenuGraphics_FinishAndUploadSharedResources(void);
extern s32 Graphics_GetScreenBlendBrightness(s32);
extern void func_020880bc(s32, s32);
extern void func_020880f0(s32, s32);
extern s32 Graphics_IsScreenFadeComplete(s32);
extern struct { u32 pad[13]; s32 f34; } data_0211d2ac;

s32 MenuGraphics_PollSharedResourceFadeIn(void)
{
    s32 r = MenuGraphics_FinishAndUploadSharedResources();
    if (r != 0 && data_0211d2ac.f34 != 0) {
        if (Graphics_GetScreenBlendBrightness(2) <= 0) {
            func_020880bc(2, 0x1e);
        } else {
            func_020880f0(2, 0x1e);
        }
        r = 0;
        data_0211d2ac.f34 = r;
    }
    if (r != 0) {
        if (Graphics_IsScreenFadeComplete(2) != 0) {
            if (data_0211d2ac.f34 == 0) {
                data_0211d2ac.f34 = 1;
                return 1;
            }
        }
    }
    return 0;
}
