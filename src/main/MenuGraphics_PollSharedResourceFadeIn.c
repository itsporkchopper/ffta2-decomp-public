#include "types.h"
extern s32 MenuGraphics_FinishAndUploadSharedResources(void);
extern s32 Graphics_GetScreenBlendBrightness(s32);
extern void Graphics_RequestBlackModeFadeIn(s32, s32);
extern void Graphics_RequestWhiteModeFadeIn(s32, s32);
extern s32 Graphics_IsScreenFadeComplete(s32);
extern struct { u32 pad[13]; s32 f34; } gMenuGraphicsLowerSubDisplayTextObjectId;

s32 MenuGraphics_PollSharedResourceFadeIn(void)
{
    s32 r = MenuGraphics_FinishAndUploadSharedResources();
    if (r != 0 && gMenuGraphicsLowerSubDisplayTextObjectId.f34 != 0) {
        if (Graphics_GetScreenBlendBrightness(2) <= 0) {
            Graphics_RequestBlackModeFadeIn(2, 0x1e);
        } else {
            Graphics_RequestWhiteModeFadeIn(2, 0x1e);
        }
        r = 0;
        gMenuGraphicsLowerSubDisplayTextObjectId.f34 = r;
    }
    if (r != 0) {
        if (Graphics_IsScreenFadeComplete(2) != 0) {
            if (gMenuGraphicsLowerSubDisplayTextObjectId.f34 == 0) {
                gMenuGraphicsLowerSubDisplayTextObjectId.f34 = 1;
                return 1;
            }
        }
    }
    return 0;
}
