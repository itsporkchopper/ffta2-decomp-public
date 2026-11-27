#include "types.h"
extern struct { s32 f0; u32 pad; s32 f8; s32 fc; u32 p2[8]; s32 f30; } gMenuGraphicsLowerSubDisplayTextObjectId;
extern struct { u16 h0; u16 h2; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern s32 Graphics_GetScreenBlendBrightness(s32);
extern void Graphics_FadeToBlack(s32, s32);
extern s32 Graphics_IsScreenFadeComplete(s32);
extern void MenuGraphics_StopSceneTask(void);
extern void Bg_ConfigureSubLayout(s32);
extern void MenuGraphics_ResetSubDisplay(void);
extern void MenuGraphics_InitializeUnitStripState(void);
extern u16 *ResourceHeap_Alloc(s32, s32);
u8 MenuGraphics_PrepareSubDisplayForMenu(s32 a)
{
    u16 *p;
    if (a == 0) {
        if (gMenuGraphicsLowerSubDisplayTextObjectId.f30 != 0) {
            if (Graphics_GetScreenBlendBrightness(2) <= 0) {
                Graphics_FadeToBlack(2, 0x1e);
            }
            gMenuGraphicsLowerSubDisplayTextObjectId.f30 = 0;
        }
        if (Graphics_IsScreenFadeComplete(2) == 0) return 0;
        MenuGraphics_StopSceneTask();
    } else {
        gMenuGraphicsLowerSubDisplayTextObjectId.f30 = 0;
    }
    gMenuGraphicsSubDisplayTransitionOffsetX.f14 = 0;
    gMenuGraphicsSubDisplayTransitionOffsetX.h0 = 0;
    gMenuGraphicsSubDisplayTransitionOffsetX.h2 = 0;
    gMenuGraphicsSubDisplayTransitionOffsetX.f10 = 0;
    Bg_ConfigureSubLayout(0);
    MenuGraphics_ResetSubDisplay();
    MenuGraphics_InitializeUnitStripState();
    gMenuGraphicsLowerSubDisplayTextObjectId.fc = -1;
    gMenuGraphicsLowerSubDisplayTextObjectId.f8 = -1;
    gMenuGraphicsLowerSubDisplayTextObjectId.f0 = -1;
    p = ResourceHeap_Alloc(4, 2);
    gMenuGraphicsSubDisplayTransitionOffsetX.f4 = (u32)p;
    *p = 0;
    gMenuGraphicsSubDisplayTransitionOffsetX.fc = 0;
    return gMenuGraphicsLowerSubDisplayTextObjectId.f30 = 1;
}
