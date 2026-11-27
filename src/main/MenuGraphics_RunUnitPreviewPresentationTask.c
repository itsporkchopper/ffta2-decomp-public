#include "types.h"
typedef struct { u16 f0; u16 f2; u16 f4; u8 f6; u8 f7; u32 f8; u8 fc; u8 fd; u8 fe[2]; u32 f10; u32 f14; u32 f18; u16 f1c; u8 pad[0x28 - 0x1e]; } S;
typedef struct { u8 pad[0xc]; void (*f0c)(s32); } Ctx;
extern struct { u32 pad[3]; u32 fc; } gMenuGraphicsLowerSubDisplayTextObjectId;
extern u8 gMenuGraphicsUpperLabelTextObjectId, gMenuGraphicsMessageLineTextObjectId;
extern u8 gJobLabelTextureCacheKeyStorage;
extern u8 gMenuGraphicsSharedSubObjPaletteResource7;
extern struct { u8 pad[0x864]; u32 f0 : 1; u32 f1 : 1; u32 f2 : 1; u32 f3 : 1; u32 f4 : 1; u32 f5 : 1; u32 f6 : 1; u32 f7 : 1; u32 f8 : 1; } data_02130510;
extern struct { u32 pad[7]; u32 f1c; } data_02130174x;
extern u32 gMenuGraphicsSubDisplayTransitionOffsetX[];
extern void MenuGraphics_BeginUnitStripMarkerDrop(void);
extern void MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers(void);
extern void Bg_SetSubScroll(s32, s32, s32);
extern void MI_CpuFill8(void *, u32, u32);
extern void EventScript_ReadSelectedMessageRecord(u32 *);
extern void Msg_GetString(u32, u32 *, u32 *);
extern u32 Obj_CreateTileText(S *);
extern u32 G2S_GetBG0CharPtr(void);

extern u32 G2S_GetBG2CharPtr(void);
extern void MI_CpuCopy8(u32, u32, u32);
extern void MenuGraphics_BeginResourceLoad(u32 *, u32, u32);
extern s32 MenuGraphics_FinishTilemapLoad(u32 *);
extern s32 MenuGraphics_FinishResourceLoad(u32 *);
extern void MenuGraphics_QueueSubBgTilemap(u32 *, u32);
extern void MenuGraphics_QueueSubObjPalette(u32 *);
extern s32 MenuGraphics_PollTilemapTransfer(u32 *);
extern s32 MenuGraphics_PollPaletteTransfer(u32 *);
extern u32 EventAudio_GetLoadedSoundEffectPlayer(void);
extern void SndPlayer_Start(u32, u32);
extern void MenuGraphics_DestroySubDisplayMessageTextIfValid(void *);
extern void MenuGraphics_DestroyUpperSubDisplayTextIfValid(void *);
extern void MenuGraphics_DestroyLowerSubDisplayTextIfValid(void *);
extern u32 G2S_GetBG2ScrPtr(void);
extern u32 G2S_GetBG0ScrPtr(void);
extern void MenuGraphics_ReleaseSubBgTilemap(u32 *, u32, u32);
extern s32 UnitList_CollectUnits(u32, u32, u32 *, u32);
extern void MenuGraphics_AppendUnitPreview(u32, u32);
extern void MenuGraphics_RunMirroredUnitPreviewSequence(Ctx *);
extern void MenuGraphics_ReleaseSubObjPalette(void *, u32);
void MenuGraphics_RunUnitPreviewPresentationTask(Ctx *c)
{
    u32 B[10];
    u32 C[9];
    u32 t1[4];
    S A;
    u32 t2[4];
    S D;
    u32 buf[6];
    s32 h;
    s32 r4, r5;
    u8 r6;
    s32 j;
    u32 r8;
    s32 i;
    r6 = 0;
    h = -1;
    r4 = 0xc0000;
    r5 = 0x1800;
    MenuGraphics_BeginUnitStripMarkerDrop();
    MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers();
    Bg_SetSubScroll(3, r6, 0xc0);
    MI_CpuFill8(&A, r6, 0x28);
    A.f18 = 1;
    A.f10 = 0;
    MI_CpuFill8(t1, r6, 0x10);
    A.f0 = 0x20;
    A.f2 = 0;
    A.f4 = 0;
    A.f6 = 0;
    EventScript_ReadSelectedMessageRecord(t1);
    if (t1[1] == 0) {
        Msg_GetString(0xbb8, &A.f8, &A.f14);
    } else {
        A.f8 = t1[1];
        A.f14 = t1[2];
    }
    A.fc = 0;
    A.fd = 0;
    A.f10 = 5;
    A.f18 = 3;
    A.f1c = 0;
    h = Obj_CreateTileText(&A);
    Bg_SetSubScroll(2, 0, 0xc0);
    r8 = G2S_GetBG0CharPtr();
    MI_CpuCopy8(r8, G2S_GetBG2CharPtr(), 0x8000);
    MI_CpuFill8(B, 0, 0x28);
    B[7] = -1;
    B[8] = 5;
    MI_CpuFill8(C, 0, 0x24);
    C[6] = -1;
    C[7] = 5;
    MenuGraphics_BeginResourceLoad(B, 9, 2);
    MenuGraphics_BeginResourceLoad(C, 10, 2);
    goto cond1;
body1:
    c->f0c(1);
cond1:
    if (MenuGraphics_FinishTilemapLoad(B) == 0) goto body1;
    if (MenuGraphics_FinishResourceLoad(C) == 0) goto body1;
    MenuGraphics_QueueSubBgTilemap(B, 2);
    C[4] = 0xe0;
    MenuGraphics_QueueSubObjPalette(C);
    goto cond2;
body2:
    c->f0c(1);
cond2:
    if (MenuGraphics_PollTilemapTransfer(B) == 0) goto body2;
    if (MenuGraphics_PollPaletteTransfer(C) == 0) goto body2;
    {
        vu16 *p = (vu16 *)0x400100c;
        *p = (*p & ~3) | 1;
        p = (vu16 *)0x400100a;
        *p = (*p & ~3) | 2;
    }
    SndPlayer_Start(EventAudio_GetLoadedSoundEffectPlayer(), 1);
loop:
    r4 -= r5;
    r5 = r5 + 0x82 + 0x600;
    if (r4 > 0) goto step;
    r6 = r6 + 1;
    if (r6 > 3) goto fin;
    r5 = (s32)(((s64)r5 * -1266 + 0x800) >> 12);
    r4 = 0;
    Bg_SetSubScroll(2, r4, r4);
    Bg_SetSubScroll(3, r4, r4);
    goto step;
fin:
    Bg_SetSubScroll(2, 0, 0);
    Bg_SetSubScroll(3, 0, 0);
    goto after;
step:
    i = r4 >> 12;
    Bg_SetSubScroll(2, 0, i);
    Bg_SetSubScroll(3, 0, i);
    c->f0c(1);
    goto loop;
after:
    MenuGraphics_DestroySubDisplayMessageTextIfValid(&gMenuGraphicsMessageLineTextObjectId);
    MenuGraphics_DestroyUpperSubDisplayTextIfValid(&gMenuGraphicsUpperLabelTextObjectId);
    MenuGraphics_DestroyLowerSubDisplayTextIfValid(&gJobLabelTextureCacheKeyStorage + 0xc);
    MI_CpuFill8(&D, 0, 0x28);
    D.f18 = 1;
    D.f10 = 0;
    MI_CpuFill8(t2, 0, 0x10);
    D.f0 = 0x20;
    D.f2 = 0;
    D.f4 = 0;
    D.f6 = 0;
    EventScript_ReadSelectedMessageRecord(t2);
    if (t2[1] == 0) {
        Msg_GetString(0xbb8, &D.f8, &D.f14);
    } else {
        D.f8 = t2[1];
        D.f14 = t2[2];
    }
    D.fc = 0;
    D.fd = 0;
    D.f10 = 5;
    D.f18 = 1;
    D.f1c = 0;
    gMenuGraphicsLowerSubDisplayTextObjectId.fc = Obj_CreateTileText(&D);
    c->f0c(1);
    r4 = G2S_GetBG2ScrPtr();
    MI_CpuCopy8(r4, G2S_GetBG0ScrPtr(), 0x800);
    MenuGraphics_ReleaseSubBgTilemap(B, 2, 1);
    MI_CpuFill8((void *)G2S_GetBG2CharPtr(), 0, 0x8000);
    Bg_SetSubScroll(2, -4, 0);
    c->f0c(1);
    {
        vu16 *p = (vu16 *)0x400100a;
        *p = *p & ~3;
        p[1] = (p[1] & ~3) | 2;
    }
    if (gMenuGraphicsSubDisplayTransitionOffsetX[7] != 0) {
        UnitList_CollectUnits(8, 0, buf, 6);
    } else {
        UnitList_CollectUnits(2, 0, buf, 6);
    }
    j = 0;
    r4 = 0;
    goto c3;
b3:
    if (buf[j] != 0) {
        MenuGraphics_AppendUnitPreview(buf[j], r4);
    }
    j++;
c3:
    if (j < 6) goto b3;
    MenuGraphics_RunMirroredUnitPreviewSequence(c);
    MenuGraphics_DestroySubDisplayMessageTextIfValid(&h);
    MenuGraphics_ReleaseSubObjPalette(&gMenuGraphicsSharedSubObjPaletteResource7, 0);
    MenuGraphics_ReleaseSubBgTilemap(B, 0, 0);
    data_02130510.f8 = 0;
    for (;;) {
        c->f0c(1);
    }
}
