#include "menu_graphics_unit_strip_storage.h"
#include "menu_graphics_task_yield_context.h"
#include "menu_graphics_shared_sub_resources.h"
#include "menu_graphics_sub_display_text.h"
#include "obj_tile_text.h"
extern u8 gMenuGraphicsUpperLabelTextObjectId, gMenuGraphicsMessageLineTextObjectId;
extern u8 gJobLabelTextureCacheKeyStorage;
extern struct { u32 pad[7]; u32 f1c; } data_02130174x;
extern u32 gMenuGraphicsSubDisplayTransitionOffsetX[];
extern void MenuGraphics_BeginUnitStripMarkerDrop(void);
extern void MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers(void);
extern void Bg_SetSubScroll(s32, s32, s32);
extern void MI_CpuFill8(void *, u32, u32);
extern void EventScript_ReadSelectedMessageRecord(u32 *);
extern void Msg_GetString(u32, u8 **, u32 *);
extern u32 G2S_GetBG0CharPtr(void);

extern u32 G2S_GetBG2CharPtr(void);
extern void MI_CpuCopy8(u32, u32, u32);
extern void MenuGraphics_BeginResourceLoad(void *, u32, u32);
extern s32 MenuGraphics_FinishTilemapLoad(MenuGraphicsTilemapResource *);
extern s32 MenuGraphics_FinishResourceLoad(MenuGraphicsPaletteResource *);
extern void MenuGraphics_QueueSubBgTilemap(MenuGraphicsTilemapResource *, u32);
extern void MenuGraphics_QueueSubObjPalette(MenuGraphicsPaletteResource *);
extern s32 MenuGraphics_PollTilemapTransfer(MenuGraphicsTilemapResource *);
extern s32 MenuGraphics_PollPaletteTransfer(MenuGraphicsPaletteResource *);
extern u32 EventAudio_GetLoadedSoundEffectPlayer(void);
extern void SndPlayer_Start(u32, u32);
extern void MenuGraphics_DestroySubDisplayMessageTextIfValid(void *);
extern void MenuGraphics_DestroyUpperSubDisplayTextIfValid(void *);
extern void MenuGraphics_DestroyLowerSubDisplayTextIfValid(void *);
extern u32 G2S_GetBG2ScrPtr(void);
extern u32 G2S_GetBG0ScrPtr(void);
extern void MenuGraphics_ReleaseSubBgTilemap(MenuGraphicsTilemapResource *, u32, u32);
extern s32 UnitList_CollectUnits(u32, u32, u32 *, u32);
extern void MenuGraphics_AppendUnitPreview(u32, u32);
extern void MenuGraphics_ReleaseSubObjPalette(MenuGraphicsPaletteResource *, u32);
void MenuGraphics_RunUnitPreviewPresentationTask(MenuGraphicsTaskYieldContextPrefix *taskContext)
{
    MenuGraphicsTilemapResource bg2TilemapLoadState;
    MenuGraphicsPaletteResource subObjPaletteLoadState;
    u32 initialMessageRecord[4];
    ObjTileTextCreateInfo overlayTextParameters;
    u32 replacementMessageRecord[4];
    ObjTileTextCreateInfo messageLineTextParameters;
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
    MI_CpuFill8(&overlayTextParameters, bounceCount, sizeof(overlayTextParameters));
    overlayTextParameters.bgIndex = 1;
    overlayTextParameters.fontPaletteEntryIndex = 0;
    MI_CpuFill8(initialMessageRecord, bounceCount, 0x10);
    overlayTextParameters.positionX = 0x20;
    overlayTextParameters.positionY = 0;
    overlayTextParameters.width = 0;
    overlayTextParameters.height = 0;
    EventScript_ReadSelectedMessageRecord(initialMessageRecord);
    if (initialMessageRecord[1] == 0) {
        Msg_GetString(0xbb8, &overlayTextParameters.encodedText, &overlayTextParameters.textMetadata);
    } else {
        overlayTextParameters.encodedText = (u8 *)initialMessageRecord[1];
        overlayTextParameters.textMetadata = initialMessageRecord[2];
    }
    overlayTextParameters.glyphAdvanceReduction = 0;
    overlayTextParameters.unused_0d = 0;
    overlayTextParameters.fontPaletteEntryIndex = 5;
    overlayTextParameters.bgIndex = 3;
    overlayTextParameters.messageId = 0;
    temporaryMessageObjectId = Obj_CreateTileText(&overlayTextParameters);
    Bg_SetSubScroll(2, 0, 0xc0);
    bg0CharacterSource = G2S_GetBG0CharPtr();
    MI_CpuCopy8(bg0CharacterSource, G2S_GetBG2CharPtr(), 0x8000);
    MI_CpuFill8(&bg2TilemapLoadState, 0, sizeof(bg2TilemapLoadState));
    bg2TilemapLoadState.screenOffset = -1;
    bg2TilemapLoadState.heapId = 5;
    MI_CpuFill8(&subObjPaletteLoadState, 0, sizeof(subObjPaletteLoadState));
    subObjPaletteLoadState.paletteOffset = -1;
    subObjPaletteLoadState.heapId = 5;
    MenuGraphics_BeginResourceLoad(&bg2TilemapLoadState, 9, 2);
    MenuGraphics_BeginResourceLoad(&subObjPaletteLoadState, 10, 2);
    goto cond1;
body1:
    taskContext->yieldToScheduler(1);
cond1:
    if (MenuGraphics_FinishTilemapLoad(&bg2TilemapLoadState) == 0) goto body1;
    if (MenuGraphics_FinishResourceLoad(&subObjPaletteLoadState) == 0) goto body1;
    MenuGraphics_QueueSubBgTilemap(&bg2TilemapLoadState, 2);
    subObjPaletteLoadState.paletteByteCount = 0xe0;
    MenuGraphics_QueueSubObjPalette(&subObjPaletteLoadState);
    goto cond2;
body2:
    taskContext->yieldToScheduler(1);
cond2:
    if (MenuGraphics_PollTilemapTransfer(&bg2TilemapLoadState) == 0) goto body2;
    if (MenuGraphics_PollPaletteTransfer(&subObjPaletteLoadState) == 0) goto body2;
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
    MI_CpuFill8(&messageLineTextParameters, 0, sizeof(messageLineTextParameters));
    messageLineTextParameters.bgIndex = 1;
    messageLineTextParameters.fontPaletteEntryIndex = 0;
    MI_CpuFill8(replacementMessageRecord, 0, 0x10);
    messageLineTextParameters.positionX = 0x20;
    messageLineTextParameters.positionY = 0;
    messageLineTextParameters.width = 0;
    messageLineTextParameters.height = 0;
    EventScript_ReadSelectedMessageRecord(replacementMessageRecord);
    if (replacementMessageRecord[1] == 0) {
        Msg_GetString(0xbb8, &messageLineTextParameters.encodedText, &messageLineTextParameters.textMetadata);
    } else {
        messageLineTextParameters.encodedText = (u8 *)replacementMessageRecord[1];
        messageLineTextParameters.textMetadata = replacementMessageRecord[2];
    }
    messageLineTextParameters.glyphAdvanceReduction = 0;
    messageLineTextParameters.unused_0d = 0;
    messageLineTextParameters.fontPaletteEntryIndex = 5;
    messageLineTextParameters.bgIndex = 1;
    messageLineTextParameters.messageId = 0;
    gMenuGraphicsLowerSubDisplayTextObjectId.messageLineTextObjectId = Obj_CreateTileText(&messageLineTextParameters);
    taskContext->yieldToScheduler(1);
    r4 = G2S_GetBG2ScrPtr();
    MI_CpuCopy8(r4, G2S_GetBG0ScrPtr(), 0x800);
    MenuGraphics_ReleaseSubBgTilemap(&bg2TilemapLoadState, 2, 1);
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
    MenuGraphics_ReleaseSubBgTilemap(&bg2TilemapLoadState, 0, 0);
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.unitPreviewPresentationActive = 0;
    for (;;) {
        taskContext->yieldToScheduler(1);
    }
}
