#include "menu_graphics_shared_sub_resources.h"
#include "menu_graphics_sub_display_text.h"
#include "sub_oam.h"
extern u32 gMenuGraphicsSubDisplayTransitionOffsetX[];
extern void Bg_SetSubScroll(s32, s32, s32);
extern void MenuGraphics_CreateLowerSubDisplayText(s32, u32);
extern void MenuGraphics_UploadSubObjPixels(void);
extern void MenuGraphics_UploadStagedSubObjPalette(void);
extern void SubOam_ClearRange(s32, s32);
extern void MTX_Scale22_(s32 *, u32, u32);
extern void MenuGraphics_DrawSubSpriteGroup(MenuGraphicsSpriteList *, u32, u32, s32, u32, s32);
extern void DC_FlushRange(void *, u32);
extern void GXS_LoadOAM(void *, u32, u32);
#pragma opt_propagation off
#pragma opt_lifetimes off
void MenuGraphics_StartLowerSubDisplayTextTransition(u32 messageId)
{
    s32 scaleMatrix[4];
    s32 r4;
    s32 r5;
    s32 r6;
    s32 r7;
    vu16 *scanlineCounter;
    if (gMenuGraphicsSubDisplayTransitionOffsetX[5] != 6) {
        gMenuGraphicsLowerSubDisplayTextObjectId.lowerTextTransitionUsesResourceReset = 0;
        r5 = 4;
    } else {
        gMenuGraphicsLowerSubDisplayTextObjectId.lowerTextTransitionUsesResourceReset = 1;
        r5 = 4;
    }
    gMenuGraphicsSubDisplayTransitionOffsetX[5] = r5;
    Bg_SetSubScroll(2, 0x100, 0xc0);
    ((s16 *)gMenuGraphicsSubDisplayTransitionOffsetX)[0] = 0x100;
    ((s16 *)gMenuGraphicsSubDisplayTransitionOffsetX)[1] = 0;
    MenuGraphics_CreateLowerSubDisplayText(2, messageId);
    gMenuGraphicsSubDisplayTransitionOffsetX[8] = 1;
    if (gMenuGraphicsLowerSubDisplayTextObjectId.lowerTextTransitionUsesResourceReset == 0) {
        return;
    }
    scanlineCounter = (vu16 *)0x4000006;
w:
    if ((s32)*scanlineCounter < 0x60) goto w;
    if ((s32)*scanlineCounter > 0x96) goto w;
    MenuGraphics_UploadSubObjPixels();
    MenuGraphics_UploadStagedSubObjPalette();
    SubOam_ClearRange(0, -1);
    MTX_Scale22_(scaleMatrix, 0x1000, 0x1000);
    r7 = scaleMatrix[0] >> 4;
    r6 = scaleMatrix[1] >> 4;
    r5 = scaleMatrix[2] >> 4;
    r4 = scaleMatrix[3] >> 4;
    SubOam_GetBuffer()[16].affineParameter = r7;
    SubOam_GetBuffer()[17].affineParameter = r6;
    SubOam_GetBuffer()[18].affineParameter = r5;
    SubOam_GetBuffer()[19].affineParameter = r4;
    MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load.lists + 0x5, 0xec, 0x40, -1, 1, -1);
    DC_FlushRange(SubOam_GetBuffer(), 0x400);
    GXS_LoadOAM(SubOam_GetBuffer(), 0, 0x400);
}
