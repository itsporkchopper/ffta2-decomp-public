#include "types.h"
typedef struct { s16 f0; s16 f2; u32 f4; u32 f8; u8 *fc; u32 f10; u32 f14; u32 pad18; u32 f1c; u8 pad20[0x28]; u32 f48; s32 f4c; } S;
typedef struct { s32 f0; s32 f4; s32 f8; u8 pad[0x30]; s32 f3c; s32 f40; s32 f44; } D;
typedef struct { u8 *pad[3]; u8 *fc; } P;
typedef struct { s32 f0; u8 pad4[0x18]; s32 f1c; s32 f20; u32 pad24[1]; } E28;
typedef struct { u32 pad[0x1b8 / 4]; s32 f1b8; u32 pad2; s32 f1c0; } X0;
typedef struct { s32 q[4]; } V4;
extern S data_02130174;
extern u8 data_021301cc[];
extern P data_02130d78;
extern P data_02130da0;
extern D gMenuGraphicsLowerSubDisplayTextObjectId;
extern E28 gMenuGraphicsFirstUnitPreviewState[];
typedef struct { u8 pad0[0x20]; s32 f20; u8 f24; u8 pad25[0xb]; } E30;
typedef struct { u8 pad6[6]; s16 h; } Q8;
extern struct {
    E30 e[9]; u32 pad1b0[2]; s32 f1b8; u32 pad1bc; s32 f1c0; u8 pad1c4[0x6c0 - 0x1c4];
    u8 f6c0; u8 pad1[0x15]; u8 f6d6; u8 pad2[0x76e - 0x6d7]; u8 f76e; u8 pad3[0x864 - 0x76f];
    u32 b0 : 1; u32 b1 : 2; u32 b3 : 1; u32 b4 : 1; u32 b5 : 2; u32 b7 : 1; u32 b8 : 1; u32 b9 : 1;
} data_02130510;
extern void SubOam_ClearRange(s32, s32);
extern void MenuGraphics_QueueSubOam(void);
extern void MTX_Scale22_(s32 *, u32, u32);
extern u8 *SubOam_GetBuffer(void);
extern void MenuGraphics_DrawSubSpriteGroup(u8 *, u32, u32, s32, u32, s32);
extern void MenuGraphics_DrawFourCornerSprites(u8 *, u32, u32, s32, u32);
extern void Bg_SetSubScroll(s32, s32, s32);
extern s32 Obj_GetTileTextMessageId(s32);
extern s32 Obj_GetTileTextSubBgLayer(s32);
extern void MenuGraphics_CreateLowerSubDisplayText(s32, s32);
extern void MenuGraphics_DestroyLowerSubDisplayTextIfValid(s32 *);
extern void MenuGraphics_UploadLowerSubDisplayTextTilemap(void);
extern void MenuGraphics_UploadSubObjPaletteWithConditionalRelease(void);
extern void DC_FlushRange(u8 *, u32);
extern void GXS_LoadOAM(u8 *, u32, u32);
extern void MenuGraphics_ReallocateAndUploadSubObjPixels(void);
extern void MenuGraphics_ReleaseStateWhenReadsComplete(void);
extern void MenuGraphics_InitializeState(void);
extern void MenuGraphics_UploadStagedSubBgTilemap(void);
extern void MenuGraphics_UploadUpperSubDisplayTextTilemap(void);
extern void MenuGraphics_UploadRetainedSubObjPixels(void);
extern void MenuGraphics_UploadRetainedSubObjPalette(void);
extern void MenuGraphics_DrawUnitStripAndPreviews(void);
extern void MenuGraphics_QueueSubBg1TilePairUpdateFromBuffers(void);
extern void MenuGraphics_QueueSubBg1TilePairUpdate(void);
extern s32 FX_Div(s32, s32);
#define HU(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define H(p, o) (*(s16 *)((u8 *)(p) + (o)))
#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_common_subs off
void MenuGraphics_DrawAndAdvanceSubDisplayTransitions(void)
{
    struct { u32 sp8; V4 vt; V4 vb; V4 vc; V4 ve; } w;
    s32 t;
    s32 i;
    u8 *p;
    s16 fd, fc, fb, fa;
    s32 k, k1, k2, k3;
    s32 r4;
    s32 d, c, b, a;
    s32 v1, v2, v3, o;
    s32 xq;
    s32 d5, c5, b5, a5;
    vu16 *vc;
    E28 *e;
    SubOam_ClearRange(0, -1);
    if (data_02130174.fc == 0) {
        MenuGraphics_QueueSubOam();
        return;
    }
    switch (data_02130174.f14) {
    case 0:
    case 12:
    case 13:
        MTX_Scale22_(w.ve.q, 0x1000, 0x1000);
        *(volatile s16 *)(data_021301cc + 6) = w.ve.q[0] >> 4;
        *(volatile s16 *)(data_021301cc + 0xe) = w.ve.q[1] >> 4;
        *(volatile s16 *)(data_021301cc + 0x16) = w.ve.q[2] >> 4;
        *(volatile s16 *)(data_021301cc + 0x1e) = *(volatile s32 *)&w.ve.q[3] >> 4;
        break;
    case 1:
        MenuGraphics_DrawSubSpriteGroup(data_02130d78.fc + 0x18, (s16)(data_02130174.f0 + 0x80), (s16)(data_02130174.f2 + 0x60), -1, 3, -1);
        Bg_SetSubScroll(2, (s16)-data_02130174.f0, (s16)-data_02130174.f2);
        break;
    case 2:
        MenuGraphics_DrawSubSpriteGroup(data_02130d78.fc + 0x18, 0x80, 0x60, -1, 3, -1);
        MenuGraphics_DrawSubSpriteGroup(data_02130d78.fc + 0x28, (s16)(data_02130174.f0 + 0xec), (s16)(data_02130174.f2 + 0x40), -1, 2, -1);
        MenuGraphics_DrawSubSpriteGroup(data_02130d78.fc, (s16)(data_02130174.f0 + 0x80), (s16)(data_02130174.f2 + 0x60), -1, 2, -1);
        break;
    case 3:
        MenuGraphics_DrawSubSpriteGroup(data_02130d78.fc + 0x18, 0x80, 0x60, -1, 3, -1);
        MenuGraphics_DrawSubSpriteGroup(data_02130d78.fc + 0x28, 0xec, 0x40, -1, 1, -1);
        MenuGraphics_DrawSubSpriteGroup(data_02130d78.fc, 0x80, 0x60, -1, 1, -1);
        MenuGraphics_DrawSubSpriteGroup(data_02130d78.fc + 8, (s16)(data_02130174.f0 + 0x80), (s16)(data_02130174.f2 + 0x60), -1, 3, -1);
        Bg_SetSubScroll(2, (s16)-data_02130174.f0, (s16)-data_02130174.f2);
        break;
    case 4:
        data_02130174.f0 -= 0xc;
        if (data_02130174.f0 <= 0) {
            r4 = Obj_GetTileTextMessageId(gMenuGraphicsLowerSubDisplayTextObjectId.f0);
            data_02130174.f0 = 0;
            data_02130174.f48 = data_02130174.f48 + 1;
            if (data_02130174.f48 > 0x1e) {
                if (Obj_GetTileTextSubBgLayer(gMenuGraphicsLowerSubDisplayTextObjectId.f0) != 1) {
                    w.sp8 = gMenuGraphicsLowerSubDisplayTextObjectId.f0;
                    MenuGraphics_CreateLowerSubDisplayText(1, r4);
                    MenuGraphics_DestroyLowerSubDisplayTextIfValid((s32 *)&w.sp8);
                    if (gMenuGraphicsLowerSubDisplayTextObjectId.f4 == 0) {
                        data_02130174.f14 = 5;
                        data_02130174.f2 = -0x1e;
                        data_02130174.f48 = 0;
                    } else {
                        vc = (vu16 *)0x4000006;
                    wl:
                        if ((s32)*vc < 0x60) goto wl;
                        if ((s32)*vc > 0x96) goto wl;
                        MenuGraphics_UploadLowerSubDisplayTextTilemap();
                        MenuGraphics_UploadSubObjPaletteWithConditionalRelease();
                        MTX_Scale22_(w.vc.q, 0x1000, 0x1000);
                        a = w.vc.q[0] >> 4;
                        b = w.vc.q[1] >> 4;
                        c = w.vc.q[2] >> 4;
                        d = w.vc.q[3] >> 4;
                        H(SubOam_GetBuffer(), 0x86) = a;
                        H(SubOam_GetBuffer(), 0x8e) = b;
                        H(SubOam_GetBuffer(), 0x96) = c;
                        H(SubOam_GetBuffer(), 0x9e) = d;
                        MenuGraphics_DrawSubSpriteGroup(data_02130da0.fc + 0x68, 0xec, 0x40, -1, 1, -1);
                        DC_FlushRange(SubOam_GetBuffer(), 0x400);
                        GXS_LoadOAM(SubOam_GetBuffer(), 0, 0x400);
                        MenuGraphics_ReallocateAndUploadSubObjPixels();
                        MenuGraphics_ReleaseStateWhenReadsComplete();
                        MenuGraphics_InitializeState();
                        data_02130174.f14 = 6;
                        data_02130174.f48 = 0;
                        break;
                    }
                }
            }
        }
        if (gMenuGraphicsLowerSubDisplayTextObjectId.f4 == 0) {
            MenuGraphics_DrawSubSpriteGroup(data_02130d78.fc + 0x18, 0x80, 0x60, -1, 3, -1);
        }
        MenuGraphics_DrawSubSpriteGroup(data_02130d78.fc + 0x28, 0xec, 0x40, -1, 1, -1);
        MenuGraphics_DrawSubSpriteGroup(data_02130d78.fc, 0x80, 0x60, -1, 1, -1);
        if (gMenuGraphicsLowerSubDisplayTextObjectId.f4 == 0) {
            MenuGraphics_DrawSubSpriteGroup(data_02130d78.fc + 8, 0x80, 0x60, -1, 3, -1);
        }
        MenuGraphics_DrawSubSpriteGroup(data_02130d78.fc + 0x10, (s16)(data_02130174.f0 + 0x80), 0x60, -1, 3, -1);
        Bg_SetSubScroll(2, (s16)-data_02130174.f0, 0);
        break;
    case 5:
        if (gMenuGraphicsLowerSubDisplayTextObjectId.f3c != 0) {
            MenuGraphics_DrawSubSpriteGroup(data_02130d78.fc + 0x18, 0x80, 0x60, -1, 3, -1);
            if (gMenuGraphicsLowerSubDisplayTextObjectId.f8 != -1) {
                MenuGraphics_DrawSubSpriteGroup(data_02130d78.fc + 0x28, 0xec, 0x40, -1, 1, -1);
                MenuGraphics_DrawSubSpriteGroup(data_02130d78.fc, 0x80, 0x60, -1, 1, -1);
                MenuGraphics_DrawSubSpriteGroup(data_02130d78.fc + 8, 0x80, 0x60, -1, 3, -1);
            }
            if (gMenuGraphicsLowerSubDisplayTextObjectId.f0 != -1) {
                MenuGraphics_DrawSubSpriteGroup(data_02130d78.fc + 0x10, 0x80, 0x60, -1, 3, -1);
            }
        }
        if (data_02130174.f2 != 0) {
            gMenuGraphicsLowerSubDisplayTextObjectId.f40 = (s32)((u32)gMenuGraphicsLowerSubDisplayTextObjectId.f40 + (u32)(gMenuGraphicsLowerSubDisplayTextObjectId.f44 / 10));
        } else {
            data_02130174.f4c = (s32)((u32)data_02130174.f4c + 1u);
            if (data_02130174.f4c > 5) {
                v1 = gMenuGraphicsLowerSubDisplayTextObjectId.f44;
                v2 = gMenuGraphicsLowerSubDisplayTextObjectId.f40;
                v3 = (s32)((u32)v2 + (u32)v1);
                gMenuGraphicsLowerSubDisplayTextObjectId.f40 = v3;
                if (v3 > 0x10000 && v1 >= 0) {
                    gMenuGraphicsLowerSubDisplayTextObjectId.f44 = -0x888;
                    gMenuGraphicsLowerSubDisplayTextObjectId.f40 = v3 + -0x888;
                    MenuGraphics_UploadStagedSubBgTilemap();
                    MenuGraphics_UploadUpperSubDisplayTextTilemap();
                    MenuGraphics_UploadLowerSubDisplayTextTilemap();
                    gMenuGraphicsLowerSubDisplayTextObjectId.f3c = 0;
                } else if (v3 < 0) {
                    gMenuGraphicsLowerSubDisplayTextObjectId.f40 = 0;
                    gMenuGraphicsLowerSubDisplayTextObjectId.f44 = 0;
                w2:
                    if ((s32)*(vu16 *)0x4000006 < 0x60) goto w2;
                    if ((s32)*(vu16 *)0x4000006 > 0x96) goto w2;
                    MenuGraphics_UploadRetainedSubObjPixels();
                    if (gMenuGraphicsLowerSubDisplayTextObjectId.f8 != -1) {
                        MTX_Scale22_(w.vb.q, 0x1000, 0x1000);
                        a5 = w.vb.q[0] >> 4;
                        b5 = w.vb.q[1] >> 4;
                        c5 = w.vb.q[2] >> 4;
                        d5 = w.vb.q[3] >> 4;
                        H(SubOam_GetBuffer(), 0x86) = a5;
                        H(SubOam_GetBuffer(), 0x8e) = b5;
                        H(SubOam_GetBuffer(), 0x96) = c5;
                        H(SubOam_GetBuffer(), 0x9e) = d5;
                        MenuGraphics_DrawSubSpriteGroup(data_02130da0.fc + 0x68, 0xec, 0x40, -1, 1, -1);
                        DC_FlushRange(SubOam_GetBuffer(), 0x400);
                        GXS_LoadOAM(SubOam_GetBuffer(), 0, 0x400);
                    }
                    MenuGraphics_UploadRetainedSubObjPalette();
                    MenuGraphics_InitializeState();
                    data_02130174.f14 = 6;
                    data_02130174.f4c = 0;
                    gMenuGraphicsLowerSubDisplayTextObjectId.f40 = 0x1000;
                    gMenuGraphicsLowerSubDisplayTextObjectId.f44 = 0x1999;
                    gMenuGraphicsLowerSubDisplayTextObjectId.f3c = 1;
                    break;
                }
            }
        }
        MenuGraphics_DrawFourCornerSprites(data_02130d78.fc + 0x20, 0x60, (s16)(data_02130174.f2 + 0x7c), 3, (gMenuGraphicsLowerSubDisplayTextObjectId.f40 >> 12) & 0xff);
        if (gMenuGraphicsLowerSubDisplayTextObjectId.f3c == 0 && gMenuGraphicsLowerSubDisplayTextObjectId.f8 != -1) {
            MenuGraphics_DrawSubSpriteGroup(data_02130d78.fc + 0x28, 0xec, 0x40, -1, 1, -1);
        }
        break;
    case 6:
        if (data_02130174.f1c != 0) {
            i = 0;
            goto c6;
        b6:
            e = &gMenuGraphicsFirstUnitPreviewState[i];
            o = i * 0x28;
            if (*(s32 *)((u8 *)e) == 6) {
                o += 0x1c;
                MenuGraphics_DrawSubSpriteGroup(data_02130da0.fc + 0x238, (s16)o, ((s32)((u32)e->f20 << 4)) >> 16, -1, 2, -1);
            }
            i++;
        c6:
            if (i < data_02130510.f76e) goto b6;
        } else if (gMenuGraphicsLowerSubDisplayTextObjectId.f8 != -1) {
            MenuGraphics_DrawSubSpriteGroup(data_02130da0.fc + 0x68, 0xec, 0x40, -1, data_02130510.b7 == 0 ? 1 : 3, -1);
        }
        break;
    case 7:
        if (data_02130510.b3 * data_02130510.b4 != 0) {
            if (data_02130510.f6d6 != 0) {
                { u8 *q = data_02130da0.fc + 0x178; MenuGraphics_DrawSubSpriteGroup(q, 0x60, 0xa9, -1, 1, -1); }
                { u8 *q = data_02130da0.fc + 0x180; MenuGraphics_DrawSubSpriteGroup(q, 0x90, 0xa9, -1, 1, -1); }
            } else {
                if (data_02130510.f6c0 != 1) {
                    { u8 *q = data_02130da0.fc + 0x178; MenuGraphics_DrawSubSpriteGroup(q, 0x60, 0xa9, -1, 1, -1); }
                }
                if (data_02130510.f6c0 != 0x14) {
                    { u8 *q = data_02130da0.fc + 0x180; MenuGraphics_DrawSubSpriteGroup(q, 0x90, 0xa9, -1, 1, -1); }
                }
            }
        }
        if (gMenuGraphicsLowerSubDisplayTextObjectId.f8 != -1) {
            MenuGraphics_DrawSubSpriteGroup(data_02130da0.fc + 0x68, 0xec, 0x40, -1, 3, -1);
        }
        MenuGraphics_DrawUnitStripAndPreviews();
        if (data_02130510.b0 == 1 && data_02130510.b9 == 0) {
            MenuGraphics_QueueSubBg1TilePairUpdateFromBuffers();
        } else {
            MenuGraphics_QueueSubBg1TilePairUpdate();
        }
        break;
    case 9:
        return;
    default:
        break;
    }
    p = SubOam_GetBuffer();
    H(p, 6) = -H(data_021301cc, 6);
    H(p, 0xe) = H(data_021301cc, 0xe);
    H(p, 0x16) = H(data_021301cc, 0x16);
    H(p, 0x1e) = H(data_021301cc, 0x1e);
    H(p, 0x86) = H(data_021301cc, 6);
    H(p, 0x8e) = H(data_021301cc, 0xe);
    H(p, 0x96) = H(data_021301cc, 0x16);
    H(p, 0x9e) = H(data_021301cc, 0x1e);
    t = FX_Div(0x1000, data_02130510.f1b8);
    MTX_Scale22_(w.vt.q, t, t);
    xq = w.vt.q[0]; fd = xq >> 4;
    xq = w.vt.q[1]; fa = xq >> 4;
    xq = w.vt.q[2]; fb = xq >> 4;
    xq = w.vt.q[3]; fc = xq >> 4;
    H(p, 0x26) = -fd;
    HU(p, 0x2e) = (u16)fa;
    HU(p, 0x36) = (u16)fb;
    HU(p, 0x3e) = (u16)fc;
    HU(p, 0xa6) = (u16)fd;
    HU(p, 0xae) = (u16)fa;
    HU(p, 0xb6) = (u16)fb;
    HU(p, 0xbe) = (u16)fc;
    t = FX_Div(0x1000, data_02130510.f1c0);
    MTX_Scale22_(w.vt.q, t, t);
    fd = w.vt.q[0] >> 4;
    fa = w.vt.q[1] >> 4;
    fb = w.vt.q[2] >> 4;
    fc = w.vt.q[3] >> 4;
    H(p, 0x46) = -fd;
    HU(p, 0x4e) = (u16)fa;
    i = 0;
    HU(p, 0x56) = (u16)fb;
    HU(p, 0x5e) = (u16)fc;
    H(p, 0xc6) = fd;
    HU(p, 0xce) = (u16)fa;
    HU(p, 0xd6) = (u16)fb;
    HU(p, 0xde) = (u16)fc;
    goto cl;
bl:
    if (data_02130510.e[i].f24 != 0) {
        if (data_02130510.e[i].f20 != 0) {
            t = FX_Div(0x1000, data_02130510.e[i].f20);
        } else {
            t = 0;
        }
        MTX_Scale22_(w.vt.q, t, t);
        a = w.vt.q[0] >> 4;
        b = w.vt.q[1] >> 4;
        c = w.vt.q[2] >> 4;
        d = w.vt.q[3] >> 4;
        k = (i + 8) * 4;
        k1 = k + 1;
        k2 = k + 2;
        ((Q8 *)p)[k].h = a;
        ((Q8 *)p)[k1].h = b;
        ((Q8 *)p)[k2].h = c;
        k1 = k + 3;
        ((Q8 *)p)[k1].h = d;
    }
    i++;
cl:
    if (i < 9) goto bl;
    MenuGraphics_QueueSubOam();
}
