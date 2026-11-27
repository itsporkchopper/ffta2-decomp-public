#include "types.h"
extern u32 gMenuGraphicsSubDisplayTransitionOffsetX[];
extern u32 gMenuGraphicsLowerSubDisplayTextObjectId[];
extern struct { u32 pad[3]; u8 *fc; } gMenuGraphicsSharedSubObjResource8LoadPrefix;
extern void Bg_SetSubScroll(s32, s32, s32);
extern void MenuGraphics_CreateLowerSubDisplayText(s32, u32);
extern void MenuGraphics_UploadSubObjPixels(void);
extern void MenuGraphics_UploadStagedSubObjPalette(void);
extern void SubOam_ClearRange(s32, s32);
extern void MTX_Scale22_(s32 *, u32, u32);
extern u8 *SubOam_GetBuffer(void);
extern void MenuGraphics_DrawSubSpriteGroup(u8 *, u32, u32, s32, u32, s32);
extern void DC_FlushRange(u8 *, u32);
extern void GXS_LoadOAM(u8 *, u32, u32);
#pragma opt_propagation off
#pragma opt_lifetimes off
void MenuGraphics_StartLowerSubDisplayTextTransition(u32 a)
{
    s32 v[4];
    s32 r4;
    s32 r5;
    s32 r6;
    s32 r7;
    vu16 *vc;
    if (gMenuGraphicsSubDisplayTransitionOffsetX[5] != 6) {
        gMenuGraphicsLowerSubDisplayTextObjectId[1] = 0;
        r5 = 4;
    } else {
        gMenuGraphicsLowerSubDisplayTextObjectId[1] = 1;
        r5 = 4;
    }
    gMenuGraphicsSubDisplayTransitionOffsetX[5] = r5;
    Bg_SetSubScroll(2, 0x100, 0xc0);
    ((s16 *)gMenuGraphicsSubDisplayTransitionOffsetX)[0] = 0x100;
    ((s16 *)gMenuGraphicsSubDisplayTransitionOffsetX)[1] = 0;
    MenuGraphics_CreateLowerSubDisplayText(2, a);
    gMenuGraphicsSubDisplayTransitionOffsetX[8] = 1;
    if (gMenuGraphicsLowerSubDisplayTextObjectId[1] == 0) {
        return;
    }
    vc = (vu16 *)0x4000006;
w:
    if ((s32)*vc < 0x60) goto w;
    if ((s32)*vc > 0x96) goto w;
    MenuGraphics_UploadSubObjPixels();
    MenuGraphics_UploadStagedSubObjPalette();
    SubOam_ClearRange(0, -1);
    MTX_Scale22_(v, 0x1000, 0x1000);
    r7 = v[0] >> 4;
    r6 = v[1] >> 4;
    r5 = v[2] >> 4;
    r4 = v[3] >> 4;
    *(s16 *)(SubOam_GetBuffer() + 0x86) = r7;
    *(s16 *)(SubOam_GetBuffer() + 0x8e) = r6;
    *(s16 *)(SubOam_GetBuffer() + 0x96) = r5;
    *(s16 *)(SubOam_GetBuffer() + 0x9e) = r4;
    MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.fc + 0x28, 0xec, 0x40, -1, 1, -1);
    DC_FlushRange(SubOam_GetBuffer(), 0x400);
    GXS_LoadOAM(SubOam_GetBuffer(), 0, 0x400);
}
