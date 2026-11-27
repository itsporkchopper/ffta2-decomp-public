#include "types.h"
typedef struct { u16 textX; u16 textY; u16 f4; u8 f6; u8 f7; u32 encodedTextAddress; u8 glyphSpacing; u8 fd; u8 fe[2]; u32 fontPaletteEntry; u32 f14; u32 subBgLayer; u16 messageId; u8 pad[0x28 - 0x1e]; } MenuGraphicsPreviewTileTextParameters;
typedef struct { u8 pad[0xc]; void (*yieldToScheduler)(s32); } MenuGraphicsTaskYieldContextPrefix;
extern struct { u32 pad[3]; u32 messageLineTextObjectId; } gMenuGraphicsLowerSubDisplayTextObjectId;
extern u8 gMenuGraphicsUpperLabelTextObjectId, gMenuGraphicsMessageLineTextObjectId;
extern u8 gJobLabelTextureCacheKeyStorage;
extern u8 gMenuGraphicsSharedSubObjPaletteResource7;
extern struct { u8 pad[0x864]; u32 f0 : 1; u32 statusDisplayEnabled : 1; u32 unitDetailsEnabled : 1; u32 f3 : 1; u32 f4 : 1; u32 f5 : 1; u32 f6 : 1; u32 f7 : 1; u32 previewPresentationActive : 1; } gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern struct { u32 pad[7]; u32 f1c; } data_02130174x;
extern u32 gMenuGraphicsSubDisplayTransitionOffsetX[];
extern void MenuGraphics_BeginUnitStripMarkerDrop(void);
extern void MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers(void);
extern void Bg_SetSubScroll(s32, s32, s32);
extern void MI_CpuFill8(void *, u32, u32);
extern void EventScript_ReadSelectedMessageRecord(u32 *);
extern void Msg_GetString(u32, u32 *, u32 *);
extern u32 Obj_CreateTileText(MenuGraphicsPreviewTileTextParameters *);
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
extern void MenuGraphics_RunMirroredUnitPreviewSequence(MenuGraphicsTaskYieldContextPrefix *);
extern void MenuGraphics_ReleaseSubObjPalette(void *, u32);
void MenuGraphics_RunUnitPreviewPresentationTask(MenuGraphicsTaskYieldContextPrefix *taskContext)
{
    u32 bg2TilemapLoadState[10];
    u32 subObjPaletteLoadState[9];
    u32 initialMessageRecord[4];
    MenuGraphicsPreviewTileTextParameters overlayTextParameters;
    u32 replacementMessageRecord[4];
    MenuGraphicsPreviewTileTextParameters messageLineTextParameters;
    u32 previewUnits[6];
    s32 temporaryMessageObjectId;
    s32 r4, scrollVelocityFx12;
    u8 bounceCount;
    s32 previewUnitIndex;
    u32 bg0CharacterSource;
    s32 subBgScrollY;
    bounceCount = 0;
    temporaryMessageObjectId = -1;
    r4 = 0xc0000;
    scrollVelocityFx12 = 0x1800;
    MenuGraphics_BeginUnitStripMarkerDrop();
    MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers();
    Bg_SetSubScroll(3, bounceCount, 0xc0);
    MI_CpuFill8(&overlayTextParameters, bounceCount, 0x28);
    overlayTextParameters.subBgLayer = 1;
    overlayTextParameters.fontPaletteEntry = 0;
    MI_CpuFill8(initialMessageRecord, bounceCount, 0x10);
    overlayTextParameters.textX = 0x20;
    overlayTextParameters.textY = 0;
    overlayTextParameters.f4 = 0;
    overlayTextParameters.f6 = 0;
    EventScript_ReadSelectedMessageRecord(initialMessageRecord);
    if (initialMessageRecord[1] == 0) {
        Msg_GetString(0xbb8, &overlayTextParameters.encodedTextAddress, &overlayTextParameters.f14);
    } else {
        overlayTextParameters.encodedTextAddress = initialMessageRecord[1];
        overlayTextParameters.f14 = initialMessageRecord[2];
    }
    overlayTextParameters.glyphSpacing = 0;
    overlayTextParameters.fd = 0;
    overlayTextParameters.fontPaletteEntry = 5;
    overlayTextParameters.subBgLayer = 3;
    overlayTextParameters.messageId = 0;
    temporaryMessageObjectId = Obj_CreateTileText(&overlayTextParameters);
    Bg_SetSubScroll(2, 0, 0xc0);
    bg0CharacterSource = G2S_GetBG0CharPtr();
    MI_CpuCopy8(bg0CharacterSource, G2S_GetBG2CharPtr(), 0x8000);
    MI_CpuFill8(bg2TilemapLoadState, 0, 0x28);
    bg2TilemapLoadState[7] = -1;
    bg2TilemapLoadState[8] = 5;
    MI_CpuFill8(subObjPaletteLoadState, 0, 0x24);
    subObjPaletteLoadState[6] = -1;
    subObjPaletteLoadState[7] = 5;
    MenuGraphics_BeginResourceLoad(bg2TilemapLoadState, 9, 2);
    MenuGraphics_BeginResourceLoad(subObjPaletteLoadState, 10, 2);
    goto cond1;
body1:
    taskContext->yieldToScheduler(1);
cond1:
    if (MenuGraphics_FinishTilemapLoad(bg2TilemapLoadState) == 0) goto body1;
    if (MenuGraphics_FinishResourceLoad(subObjPaletteLoadState) == 0) goto body1;
    MenuGraphics_QueueSubBgTilemap(bg2TilemapLoadState, 2);
    subObjPaletteLoadState[4] = 0xe0;
    MenuGraphics_QueueSubObjPalette(subObjPaletteLoadState);
    goto cond2;
body2:
    taskContext->yieldToScheduler(1);
cond2:
    if (MenuGraphics_PollTilemapTransfer(bg2TilemapLoadState) == 0) goto body2;
    if (MenuGraphics_PollPaletteTransfer(subObjPaletteLoadState) == 0) goto body2;
    {
        vu16 *subBgPriorityRegister = (vu16 *)0x400100c;
        *subBgPriorityRegister = (*subBgPriorityRegister & ~3) | 1;
        subBgPriorityRegister = (vu16 *)0x400100a;
        *subBgPriorityRegister = (*subBgPriorityRegister & ~3) | 2;
    }
    SndPlayer_Start(EventAudio_GetLoadedSoundEffectPlayer(), 1);
loop:
    r4 -= scrollVelocityFx12;
    scrollVelocityFx12 = scrollVelocityFx12 + 0x82 + 0x600;
    if (r4 > 0) goto step;
    bounceCount = bounceCount + 1;
    if (bounceCount > 3) goto fin;
    scrollVelocityFx12 = (s32)(((s64)scrollVelocityFx12 * -1266 + 0x800) >> 12);
    r4 = 0;
    Bg_SetSubScroll(2, r4, r4);
    Bg_SetSubScroll(3, r4, r4);
    goto step;
fin:
    Bg_SetSubScroll(2, 0, 0);
    Bg_SetSubScroll(3, 0, 0);
    goto after;
step:
    subBgScrollY = r4 >> 12;
    Bg_SetSubScroll(2, 0, subBgScrollY);
    Bg_SetSubScroll(3, 0, subBgScrollY);
    taskContext->yieldToScheduler(1);
    goto loop;
after:
    MenuGraphics_DestroySubDisplayMessageTextIfValid(&gMenuGraphicsMessageLineTextObjectId);
    MenuGraphics_DestroyUpperSubDisplayTextIfValid(&gMenuGraphicsUpperLabelTextObjectId);
    MenuGraphics_DestroyLowerSubDisplayTextIfValid(&gJobLabelTextureCacheKeyStorage + 0xc);
    MI_CpuFill8(&messageLineTextParameters, 0, 0x28);
    messageLineTextParameters.subBgLayer = 1;
    messageLineTextParameters.fontPaletteEntry = 0;
    MI_CpuFill8(replacementMessageRecord, 0, 0x10);
    messageLineTextParameters.textX = 0x20;
    messageLineTextParameters.textY = 0;
    messageLineTextParameters.f4 = 0;
    messageLineTextParameters.f6 = 0;
    EventScript_ReadSelectedMessageRecord(replacementMessageRecord);
    if (replacementMessageRecord[1] == 0) {
        Msg_GetString(0xbb8, &messageLineTextParameters.encodedTextAddress, &messageLineTextParameters.f14);
    } else {
        messageLineTextParameters.encodedTextAddress = replacementMessageRecord[1];
        messageLineTextParameters.f14 = replacementMessageRecord[2];
    }
    messageLineTextParameters.glyphSpacing = 0;
    messageLineTextParameters.fd = 0;
    messageLineTextParameters.fontPaletteEntry = 5;
    messageLineTextParameters.subBgLayer = 1;
    messageLineTextParameters.messageId = 0;
    gMenuGraphicsLowerSubDisplayTextObjectId.messageLineTextObjectId = Obj_CreateTileText(&messageLineTextParameters);
    taskContext->yieldToScheduler(1);
    r4 = G2S_GetBG2ScrPtr();
    MI_CpuCopy8(r4, G2S_GetBG0ScrPtr(), 0x800);
    MenuGraphics_ReleaseSubBgTilemap(bg2TilemapLoadState, 2, 1);
    MI_CpuFill8((void *)G2S_GetBG2CharPtr(), 0, 0x8000);
    Bg_SetSubScroll(2, -4, 0);
    taskContext->yieldToScheduler(1);
    {
        vu16 *subBgPriorityRegister = (vu16 *)0x400100a;
        *subBgPriorityRegister = *subBgPriorityRegister & ~3;
        subBgPriorityRegister[1] = (subBgPriorityRegister[1] & ~3) | 2;
    }
    if (gMenuGraphicsSubDisplayTransitionOffsetX[7] != 0) {
        UnitList_CollectUnits(8, 0, previewUnits, 6);
    } else {
        UnitList_CollectUnits(2, 0, previewUnits, 6);
    }
    previewUnitIndex = 0;
    r4 = 0;
    goto c3;
b3:
    if (previewUnits[previewUnitIndex] != 0) {
        MenuGraphics_AppendUnitPreview(previewUnits[previewUnitIndex], r4);
    }
    previewUnitIndex++;
c3:
    if (previewUnitIndex < 6) goto b3;
    MenuGraphics_RunMirroredUnitPreviewSequence(taskContext);
    MenuGraphics_DestroySubDisplayMessageTextIfValid(&temporaryMessageObjectId);
    MenuGraphics_ReleaseSubObjPalette(&gMenuGraphicsSharedSubObjPaletteResource7, 0);
    MenuGraphics_ReleaseSubBgTilemap(bg2TilemapLoadState, 0, 0);
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.previewPresentationActive = 0;
    for (;;) {
        taskContext->yieldToScheduler(1);
    }
}
