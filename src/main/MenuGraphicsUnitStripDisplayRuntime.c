#include "menu_graphics_unit_strip_storage.h"
#include "menu_graphics_task_yield_context.h"
#include "menu_graphics_unit_resource_io.h"
#include "menu_graphics_unit_resource.h"
#include "obj_tile_text.h"
#include "obj_window.h"
#include "item_data.h"
#include "menu_graphics_shared_sub_resources.h"
#include "menu_graphics_position_load.h"
#include "unit.h"

typedef struct {
    u16 resourceId;
    u16 reserved;
    u32 byteCount;
    void *buffer;
} MenuGraphicsBufferCopyCacheEntry;

typedef struct { u8 a, b, c, d; } ItemPropertyIconPriorities;


typedef struct { u32 formatType, b; u8 *operand; u32 fieldWidth, g, h; } MenuGraphicsEncodedValueFormatView;
typedef struct { s32 noStripSpriteGroups; u8 propertyIconCounts[4]; s32 formattedOrderValue; MenuGraphicsEncodedValueFormatView valueFormat; u8 formattedValueText[0x40]; ObjTileTextCreateInfo detailTextParameters; ObjTileTextCreateInfo statusTextParameters; s32 cachedOrderUnits[20]; } MenuGraphicsUnitStripDrawWorkspace;

typedef struct {
    s16 transitionOffsetX;
    s16 transitionOffsetY;
    u32 subBg1TileValueBuffer;
    u32 unitArchiveIndexAddress;
    u32 sharedSubResourcesEnabled;
    u32 mirroredPreviewSequenceComplete;
    s32 subDisplayState;
    u32 reserved18[4];
    u32 sharedSubDisplaySetupRequested;
} MenuGraphicsSubDisplayTransitionView;

typedef struct {
    s32 lowerTextObjectId;
    s32 lowerTextTransitionUsesResourceReset;
    s32 upperLabelTextObjectId;
    s32 messageLineTextObjectId;
    u8 pad10[0x20];
    s32 menuPreparationFadeStartPending;
    s32 sharedResourceFadeStartPending;
} MenuGraphicsSubDisplayTextStateView;

typedef struct {
    u16 upperTextMessageId;
    u16 lowerTextMessageId;
    union {
        u8 packedFlags;
        struct {
            u8 setupTaskComplete : 1;
            u8 useMirroredUnitPreviews : 1;
            u8 useBattleOrderUnitStrip : 1;
        } bits;
    } flags;
    u8 resetTail;
} SubDisplaySetupRequestStateView;

typedef struct {
    u32 field00;
    u32 field04;
    u32 field08;
    void (*yieldCallback)(s32);
} SubDisplaySetupTaskPrefixView;

extern MenuGraphicsBufferCopyCacheEntry gMenuGraphicsBufferCopyCacheEntries[12];
extern MenuGraphicsSubDisplayTransitionView gMenuGraphicsSubDisplayTransitionOffsetX;
extern MenuGraphicsSubDisplayTextStateView gMenuGraphicsLowerSubDisplayTextObjectId;
extern SubDisplaySetupRequestStateView gMenuGraphicsSubDisplaySetupStateStorage;
extern ItemPropertyIconPriorities gMenuGraphicsItemPropertyIconPriorities;
extern u8 gMenuGraphicsUnitPropertyIconStates[];
extern s16 gMenuGraphicsUnitStripPropertyIconLayout[];
extern u8 gMenuGraphicsUnitStripFormattedValueTextBuffer[];
extern s16 gMenuGraphicsUnitStripFirstSlotX[];
extern u8 gMenuGraphicsUpperSubDisplayTextTilemapBackup[];
extern u8 gMenuGraphicsLowerSubDisplayTextTilemapBackup[];
extern u8 gMenuSubResPosLoadPathFmt[];
extern u8 gAtlRomIndexPath[];

s32 MenuGraphics_FinishAndUploadSharedResourcesThunk(void);

extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);
extern void MI_CpuCopy8(const void *source, void *destination, u32 byteCount);
extern void DC_FlushRange(const void *address, u32 byteCount);
extern s32 FX_DivS32(s32 numerator, s32 denominator);
extern s32 FX_ModS32(s32 numerator, s32 denominator);
extern s32 ResourceHeap_Alloc(u32 heapId, u32 sizeBytes);
extern s32 ResourceHeap_Free(u32 heapId, u32 address);
extern u32 Mem_AllocSigned(s32 heapId, s32 byteCount);
extern u32 Mem_AllocFromHeap(u32 heapId, s32 size, u32 unusedParameter, s32 fromFront);
extern void Mem_FreeThunk(u32 address);
extern void *FileEntry_Open(u32 pathAddress);
extern u32 FileEntry_GetSize(FileEntrySlot *entry);
extern void FileEntry_StartRead(FileEntrySlot *entry, u32 destinationAddress, u32 byteCount);
extern u32 FileEntry_IsDone(FileEntrySlot *entry);
extern void FileEntry_Close(FileEntrySlot *entry);
extern void FileEntry_ReadBlocking(FileEntrySlot *entry, u32 destinationAddress, u32 byteCount);
extern s32 TransferQueue_Push(u32 queueId, u32 destination, u32 source, u32 byteCount);
extern s32 Language_GetResourceCode(void);
extern void OS_SPrintf(char *, void *, s32);
extern u32 Unit_GetProperty(u32 unit, s32 propertyId);
extern u32 Unit_GetBattleSlotProperty(u32, u32);
extern s32 ItemData_IsWeapon(u32 itemId);
extern void Obj_DestroyById(s32 *objectId);
extern ObjWindow *Obj_FindById(s32 objectId);
extern s32 Msg_GetString(u32, void *, void *);
extern s32 Msg_MeasureMaxLineWidth(u32, u32);
extern s32 Msg_LoadGroup(s32, s32, s32);
extern s32 MsgGroup_GetLoadState(s32);
extern void MsgGroup_Unload(s32);
extern s32 Text_GetLineWidth(void *, u32);
extern void Text_FormatEncodedValue(void *, void *);
extern void Text_Concat(void *, s32, void *);
extern void Sound_PlayMenuEffect(s32);
extern s32 Array_ContainsPointer(u32, void *, s32);
extern void UnitList_CollectUnits(s32, s32, void *, s32);
extern u32 ClanPub_HasValueInOtherEntries(u32);
extern void Battle_CopyCachedUnitOrder(void *, u32, u32);
extern s32 MenuGraphics_GetSelectedUnit(void);
extern s32 UnitActor_GetStatusIconIndex(u32, u32);
extern u8 UnitActor_GetStatusIconPaletteIndex(u32);
extern MenuGraphicsSpriteList *MenuGraphics_FindUnitSpriteGroup(void *);
extern void MenuGraphics_DrawSubSpritesWithFixedPointYScale(void *, s32, s32, s32);
extern void MenuGraphics_DrawSubSpritesWithFloatYScale(void *, s32, s32, s32);
extern void MenuGraphics_DrawSubSpriteGroup(MenuGraphicsSpriteList *, s32, s32, s32, u8, s8);
extern MenuGraphicsUnitTransferSlot *MenuGraphics_FindUnitTransferSlot(void *);
extern void MenuGraphics_QueueUnitResourceTransfers(MenuGraphicsUnitTransferSlot *);
extern void MenuGraphics_UpdateUnitAnimationAndPalettes(void);
extern void MenuGraphics_EnableUnitAnimationAdvance(void);
extern void MenuGraphics_RefreshUnitStripFlagBits(void);
extern u32 MenuGraphics_FindUnitResourceSlot(u32);
extern u32 MenuGraphics_FindUnitResourceBufferIndex(u32);
extern void MenuGraphics_ResetUnitResourceSlot(u32);
extern void MenuGraphics_ReleaseUnitTransferSlot(u32);
extern void MenuGraphics_EnsureUnitStripTransfers(void *);
extern void MenuGraphics_AppendUnitPreview(u32, s32);
extern void MenuGraphics_BeginResourceLoad(void *, s32, s32);
extern void MenuGraphics_ReleaseSubBgPalette(MenuGraphicsPaletteResource *, s32);
extern void MenuGraphics_ReleaseSubBgCharacters(MenuGraphicsCharacterResource *, s32, s32);
extern void MenuGraphics_ReleaseSubBgTilemap(MenuGraphicsTilemapResource *, s32, s32);
extern void SubBgChar_FreeTiles(s32, u32);
extern void MenuGraphics_ReleaseSubObjPalette(MenuGraphicsPaletteResource *, s32);
extern void MenuGraphics_ReleaseSprites(MenuGraphicsSpriteResource *, s32);
extern s32 Graphics_GetScreenBlendBrightness(s32);
extern void Graphics_FadeToBlack(s32, s32);
extern s32 Graphics_IsScreenFadeComplete(s32);
extern void Graphics_RequestBlackModeFadeIn(s32, s32);
extern void Graphics_RequestWhiteModeFadeIn(s32, s32);
extern void MenuGraphics_StopSceneTask(void);
extern void Bg_ConfigureSubLayout(s32);
extern void Bg_SetSubScroll(s32, s32, s32);
extern void MenuGraphics_ResetSubDisplay(void);
extern void MenuGraphics_ClearUnitPreviewEntries(void);
extern void MenuGraphics_StartSubDisplayMessageTransition(s32);
extern void MenuGraphics_StartUpperSubDisplayTextTransition(u32);
extern void MenuGraphics_StartLowerSubDisplayTextTransition(u32);
extern s32 MenuGraphics_InitializeBattleOrderUnitStrip(void);
extern s32 MenuGraphics_InitializeCollectedUnitStrip(void);
extern void MenuGraphics_BeginUnitBg2ImageLoad(u32);
extern s32 MenuGraphics_FinishMirroredUnitBg2Images(u32, u32);
extern s32 MenuGraphics_FinishResourceLoad(MenuGraphicsPaletteResource *);
extern void MenuGraphics_UploadSubBgPalette(MenuGraphicsPaletteResource *);
extern s32 MenuGraphics_FinishCharacterLoad(MenuGraphicsCharacterResource *);
extern void MenuGraphics_UploadSubBgCharacters(MenuGraphicsCharacterResource *, s32);
extern s32 MenuGraphics_FinishTilemapLoad(MenuGraphicsTilemapResource *);
extern void MenuGraphics_UploadSubBgTilemap(MenuGraphicsTilemapResource *, s32);
extern s32 SubBgChar_AllocTiles(s32, s32);
extern void GXS_LoadBG1Char(void *, s32, s32);
extern void GXS_LoadBG0Scr(u32, u32, u32);
extern void MenuGraphics_UploadSubObjPalette(MenuGraphicsPaletteResource *);
extern s32 MenuGraphics_FinishSpriteLoad(MenuGraphicsSpriteResource *);
extern void MenuGraphics_UploadSubObjTextures(MenuGraphicsSpriteResource *);

#pragma opt_strength_reduction off
void MenuGraphics_InitializeUnitStripState(void)
{
    u32 stripSlotIndex;
    MI_CpuFill8(&gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix, 0, sizeof(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix));
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.stripState = 0;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.primaryScaleFx12 = 0x2000;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.secondaryScaleFx12 = 0x2000;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentationBytes.cachedStatusFlag = 0xff;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.statusTextObjectId = -1;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.detailTextObjectId = -1;
    stripSlotIndex = 0;
    goto cond;
body:
    gMenuGraphicsUnitPropertyIconStates[stripSlotIndex] = 1;
    stripSlotIndex++;
cond:
    if (stripSlotIndex < 9) goto body;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.centerScaleUpdateEnabled = 1;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition = 1;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.lastDigitOrderPosition = 0xff;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.tensDigitTileIndex = 0;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.onesDigitTileIndex = 0;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentationBytes.stripDisplayMode = 0;
}
#pragma opt_strength_reduction reset

void MenuGraphics_ResetStatusTextCache(u32 cachedDetailMessageId)
{
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.detailTextObjectId != -1)
        Obj_DestroyById(&gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.detailTextObjectId);
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.cachedDetailMessageId = cachedDetailMessageId;
}

void MenuGraphics_ClearUnitStripTextObjects(void)
{
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.statusTextObjectId != -1)
        Obj_DestroyById(&gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.statusTextObjectId);
    MenuGraphics_ResetStatusTextCache(0);
}

void MenuGraphics_ClearStatusTextObject(void)
{
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentationBytes.cachedStatusFlag = 0xff;
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.statusTextObjectId != -1)
        Obj_DestroyById(&gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.statusTextObjectId);
}

void MenuGraphics_RebuildUnitStatusIconSelection(UnitActorStatusIconAnimation *statusIcons, s32 unit)
{
    s32 requireIconMapping = 1;
    s32 selectedUnit = MenuGraphics_GetSelectedUnit();
    if (unit == 0) {
        statusIcons->statusCount = 0;
        return;
    }
    if (unit == selectedUnit) requireIconMapping = 0;
    UnitActor_RebuildStatusIconSelection((void *)unit, statusIcons, requireIconMapping);
}

void MenuGraphics_ApplyItemPropertyIconState(ItemDataRecord *itemRecord)
{
    s32 itemValue12Index = itemRecord->unk_12 - 1;
    u8 newIconState;
    u8 iconStateIndex = itemValue12Index / 5 + 1;
    u8 priorityIndex = itemValue12Index % 5;
    ItemPropertyIconPriorities iconPriorities = gMenuGraphicsItemPropertyIconPriorities;
    if (priorityIndex == 4) return;
    newIconState = *(u8 *)(priorityIndex + (u32)&iconPriorities);
    if (gMenuGraphicsUnitPropertyIconStates[iconStateIndex] >= newIconState) {
        if (gMenuGraphicsUnitPropertyIconStates[iconStateIndex] != 1 || newIconState != 0) return;
    }
    gMenuGraphicsUnitPropertyIconStates[iconStateIndex] = newIconState;
}

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void MenuGraphics_RebuildUnitPropertyIconStates(u32 unit, s32 forceRebuild)
{
    s32 i;
    u16 *itemIds;
    u8 elementFlags[9];
    if (unit == 0) return;
    if (forceRebuild == 0 && unit == gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.cachedPropertyIconUnit) return;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.cachedPropertyIconUnit = unit;
    MI_CpuCopy8((void *)Unit_GetProperty(unit, 0x13), gMenuGraphicsUnitPropertyIconStates, 9);
    itemIds = (u16 *)Unit_GetProperty(unit, 0x25);
    i = 0;
    goto c1;
b1:
    {
        ItemDataRecord *itemRecord = ItemData_GetRecord(itemIds[i]);
        if (itemIds[i] != 0 && itemRecord != 0) {
            u32 itemValue12 = itemRecord->unk_12;
            if (itemValue12 >= 1 && itemValue12 <= 0x27) MenuGraphics_ApplyItemPropertyIconState(itemRecord);
        }
    }
    i++;
c1:
    if (i < 5) goto b1;
    MI_CpuFill8(elementFlags, 0, 9);
    i = 0;
    goto c2;
b2:
    {
        ItemDataRecord *itemRecord = ItemData_GetRecord(itemIds[i]);
        if (itemIds[i] != 0 && itemRecord != 0 && ItemData_IsWeapon(itemIds[i]) == 0) {
            if (itemRecord->unk_04 != 0) elementFlags[itemRecord->unk_04] = 1;
        }
    }
    i++;
c2:
    if (i < 5) goto b2;
    i = 0;
    goto c3;
b3:
    if (elementFlags[i] == 1) {
        if (gMenuGraphicsUnitPropertyIconStates[i] <= 1) gMenuGraphicsUnitPropertyIconStates[i] = 2;
    }
    i++;
c3:
    if (i < 9) goto b3;
}
#pragma opt_lifetimes reset
#pragma opt_strength_reduction reset

s32 Math_SubtractAndClampMinimum(s32 *value, s32 amount, s32 minimum)
{
    s32 difference = *value - amount;
    *value = difference;
    if (difference < minimum) {
        *value = minimum;
        return 1;
    }
    return 0;
}

#pragma opt_common_subs off
#pragma opt_loop_invariants off
s32 MenuGraphics_IsUnitStripEntryFlagSet(void *unit)
{
    s32 entryIndex = 0;
    goto cond;
body:
    if ((void *)gMenuGraphicsCollectedUnitStripUnits[entryIndex] == unit) return gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.flags[entryIndex].marked == 1;
    entryIndex++;
cond:
    if (entryIndex < gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.collectedUnitCount) goto body;
    return 0;
}
#pragma opt_loop_invariants reset
#pragma opt_common_subs reset

#pragma opt_strength_reduction off
#pragma opt_propagation off
MenuGraphicsBufferCopyCacheEntry *MenuGraphics_FindCachedBufferCopyById(u32 resourceId)
{
    s32 bufferCopyEntryIndex = 0;
    goto cond;
body:
    if (resourceId == gMenuGraphicsBufferCopyCacheEntries[bufferCopyEntryIndex].resourceId) return &gMenuGraphicsBufferCopyCacheEntries[bufferCopyEntryIndex];
    bufferCopyEntryIndex++;
cond:
    if (bufferCopyEntryIndex < 12) goto body;
    return 0;
}
#pragma opt_propagation reset
#pragma opt_strength_reduction reset

#pragma opt_strength_reduction off
s32 MenuGraphics_StoreBufferCopyById(u16 resourceId, u32 byteCount, void *source)
{
    s32 bufferCopyEntryIndex = 0;
    goto cond;
body:
    {
        MenuGraphicsBufferCopyCacheEntry *cacheEntry = &gMenuGraphicsBufferCopyCacheEntries[bufferCopyEntryIndex];
        if (cacheEntry->resourceId == 0) {
            cacheEntry->resourceId = resourceId;
            cacheEntry->byteCount = byteCount;
            cacheEntry->buffer = (void *)ResourceHeap_Alloc(4, byteCount);
            MI_CpuCopy8(source, cacheEntry->buffer, byteCount);
            return 1;
        }
    }
    bufferCopyEntryIndex++;
cond:
    if (bufferCopyEntryIndex < 12) goto body;
    return 0;
}
#pragma opt_strength_reduction reset

#pragma opt_strength_reduction off
void MenuGraphics_ReleaseCachedResourceCopies(void)
{
    s32 bufferCopyEntryIndex = 0;
    goto cond;
body:
    {
        MenuGraphicsBufferCopyCacheEntry *cacheEntry = &gMenuGraphicsBufferCopyCacheEntries[bufferCopyEntryIndex];
        cacheEntry->resourceId = 0;
        cacheEntry->byteCount = 0;
        if (cacheEntry->buffer != 0) {
            ResourceHeap_Free(4, (u32)cacheEntry->buffer);
            cacheEntry->buffer = 0;
        }
    }
    bufferCopyEntryIndex++;
cond:
    if (bufferCopyEntryIndex < 12) goto body;
}
#pragma opt_strength_reduction reset

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
#define STRIP_MARKER_X(idx) ((s16)((((idx) << 3) + 0x7c) - ((gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition - 1) << 3)))
#define SHARED_SUB_OBJ_SPRITE_GROUPS (gMenuGraphicsSharedSubObjResource5LoadPrefix.lists)
void MenuGraphics_DrawUnitStripAndPreviews(void)
{
    MenuGraphicsUnitStripStorage *unitStripState;
    MenuGraphicsSpriteList *unitSpriteGroup;
    s32 hasMoreMarkerEntries;
    MenuGraphicsUnitStripDrawWorkspace drawWorkspace;
    u32 r4;
    s32 drawEntryIndex;
    u32 r6;
    u32 centerUnit;
    MenuGraphicsUnitStripSlot *stripEntry;
    u32 r9;
    s32 decimalQuotient;
    s32 unitFlagTestPassed;
    u8 *propertyIconGroupCounts;
    s32 *cachedUnitOrder;
    u32 wrappedMarkerIndex;
    s32 markerIndex;
    MenuGraphicsSpriteList *markerSpriteData;
    MenuGraphicsUnitStripMarkerState *stripMarkerState;
    MenuGraphicsSpriteList *indicatorSpriteGroup;
    s32 cc;
    s32 previewByteOffset;
    unitStripState = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
    drawWorkspace.noStripSpriteGroups = 1;
    centerUnit = unitStripState->slots[4].unit;
    drawEntryIndex = 0;
    goto cond;
body:
    stripEntry = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[drawEntryIndex];
    unitSpriteGroup = MenuGraphics_FindUnitSpriteGroup(stripEntry);
    if (unitSpriteGroup == 0) goto next;
    ((volatile MenuGraphicsUnitStripDrawWorkspace *)&drawWorkspace)->noStripSpriteGroups = 0;
    unitStripState = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
    if (((volatile MenuGraphicsUnitStripStorage *)unitStripState)->presentationBytes.stripDisplayMode == 0) {
        if (unitStripState->presentation.selectedOrderPosition + drawEntryIndex - 5 >= 0x14) goto after;
    }
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.statusDisplayEnabled != 0) {
        r6 = UnitActor_StepStatusIconAnimation(&stripEntry->statusIcons);
        r4 = UnitActor_GetStatusIconIndex(stripEntry->statusIcons.selectedStatusFlag, stripEntry->unit);
        if (drawEntryIndex == 4) {
            if (stripEntry->statusIcons.statusCount == 0) {
                if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.statusTextObjectId != -1)
                    Obj_DestroyById(&gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.statusTextObjectId);
                goto L7398;
            }
            if ((stripEntry->statusIcons.statusCount == 1 || r6 != 0) && r4 != -1) {
                r9 = (s8)(drawEntryIndex + 8);
                if (stripEntry->statusIcons.statusCount == 1) r9 = -1;
                MenuGraphics_DrawSubSpriteGroup(SHARED_SUB_OBJ_SPRITE_GROUPS + (r4 + 0xf), 0x14, 0x68, r9, 2, UnitActor_GetStatusIconPaletteIndex(r4));
            }
            r9 = UnitActor_GetSelectedStatusIconOrdinal(&stripEntry->statusIcons);
            r4 = FX_ModS32(r9, 10);
            decimalQuotient = FX_DivS32(r9, 10);
            MenuGraphics_DrawSubSpriteGroup(SHARED_SUB_OBJ_SPRITE_GROUPS + (r4 + 0x3c), 0x18, 0x61, -1, 2, 3);
            r4 = decimalQuotient;
            MenuGraphics_DrawSubSpriteGroup(SHARED_SUB_OBJ_SPRITE_GROUPS + (r4 + 0x3c), 0x13, 0x61, -1, 2, 3);
            r9 = stripEntry->statusIcons.statusCount;
            r4 = FX_ModS32(r9, 10);
            decimalQuotient = FX_DivS32(r9, 10);
            MenuGraphics_DrawSubSpriteGroup(SHARED_SUB_OBJ_SPRITE_GROUPS + (r4 + 0x3c), 0x26, 0x61, -1, 2, 3);
            r4 = decimalQuotient;
            MenuGraphics_DrawSubSpriteGroup(SHARED_SUB_OBJ_SPRITE_GROUPS + (r4 + 0x3c), 0x21, 0x61, -1, 2, 3);
            MenuGraphics_DrawSubSpriteGroup(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x46, 0x80, 0x5f, -1, 2, -1);
            if (stripEntry->statusIcons.statusCount == 1 || r6 != 0) {
                if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentationBytes.cachedStatusFlag == stripEntry->statusIcons.selectedStatusFlag && gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.statusTextObjectId != -1) goto L7398;
                r4 = (u16)(stripEntry->statusIcons.selectedStatusFlag + 0x2ee0);
                if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.statusTextObjectId != -1)
                    Obj_DestroyById(&gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.statusTextObjectId);
                MI_CpuFill8(&drawWorkspace.statusTextParameters, 0, sizeof(drawWorkspace.statusTextParameters));
                drawWorkspace.statusTextParameters.bgIndex = 1;
                drawWorkspace.statusTextParameters.fontPaletteEntryIndex = 0;
                drawWorkspace.statusTextParameters.positionX = 0x28;
                drawWorkspace.statusTextParameters.positionY = 0x68;
                Msg_GetString(r4, &drawWorkspace.statusTextParameters.encodedText, &drawWorkspace.statusTextParameters.textMetadata);
                drawWorkspace.statusTextParameters.messageId = r4;
                gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.statusTextObjectId = Obj_CreateTileText(&drawWorkspace.statusTextParameters);
                gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentationBytes.cachedStatusFlag = stripEntry->statusIcons.selectedStatusFlag;
            } else if (stripEntry->statusIcons.statusCount != 1) {
                if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.statusTextObjectId != -1)
                    Obj_DestroyById(&gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.statusTextObjectId);
            }
        } else {
            if (r6 != 0 && r4 != -1) {
                MenuGraphics_DrawSubSpriteGroup(SHARED_SUB_OBJ_SPRITE_GROUPS + (r4 + 0xf), (s16)(stripEntry->drawX - 8), (s16)(stripEntry->statusIcons.iconYOffset + 0x86), (s8)(drawEntryIndex + 8), 1, UnitActor_GetStatusIconPaletteIndex(r4));
            }
        }
    }
L7398:
    if (drawEntryIndex == 4 && gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.unitDetailsEnabled != 0) {
        r6 = (u16)Unit_GetProperty(centerUnit, 0xc);
        r4 = 0;
        unitFlagTestPassed = ((Unit_GetProperty(centerUnit, 8) & 0x20) != 0) ? 1 : r4;
        if (unitFlagTestPassed != 0) {
            unitFlagTestPassed = ((Unit_GetProperty(centerUnit, 8) & 0x80) != 0) ? 1 : 0;
            if (unitFlagTestPassed != 0) r4 = 1;
        }
        if (r4 != 0) {
            MenuGraphics_DrawSubSpriteGroup(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x48, 0x80, 0x5f, -1, 2, -1);
        } else {
            r9 = Unit_GetProperty(centerUnit, 0xe);
            r4 = FX_ModS32(r9, 10);
            decimalQuotient = FX_DivS32(r9, 10);
            MenuGraphics_DrawSubSpriteGroup(SHARED_SUB_OBJ_SPRITE_GROUPS + (r4 + 0x3c), 0x9a, 0x61, -1, 2, -1);
            r4 = decimalQuotient;
            MenuGraphics_DrawSubSpriteGroup(SHARED_SUB_OBJ_SPRITE_GROUPS + (r4 + 0x3c), 0x95, 0x61, -1, 2, -1);
            if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[4].alternateSpriteVariant == 1) {
                MenuGraphics_DrawSubSpriteGroup(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x4a, 0x80, 0x5f, -1, 2, -1);
            } else {
                MenuGraphics_DrawSubSpriteGroup(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x3b, 0x80, 0x5f, -1, 2, -1);
            }
        }
        if (r6 == gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.cachedDetailMessageId) {
            r4 = 0;
            unitFlagTestPassed = ((Unit_GetProperty(centerUnit, 8) & 0x20) != 0) ? 1 : r4;
            if (unitFlagTestPassed != 0) {
                unitFlagTestPassed = ((Unit_GetProperty(centerUnit, 8) & 0x80) != 0) ? 1 : 0;
                if (unitFlagTestPassed != 0) r4 = 1;
            }
            if (r4 == 0) goto L7754;
            if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.bit11 != 1) goto L7754;
        }
        MenuGraphics_ResetStatusTextCache(r6);
        MI_CpuFill8(&drawWorkspace.detailTextParameters, 0, sizeof(drawWorkspace.detailTextParameters));
        drawWorkspace.detailTextParameters.bgIndex = 1;
        drawWorkspace.detailTextParameters.positionY = 0x68;
        r4 = 0;
        drawWorkspace.detailTextParameters.fontPaletteEntryIndex = r4;
        r4 = 0;
        unitFlagTestPassed = ((Unit_GetProperty(centerUnit, 8) & 0x20) != 0) ? 1 : r4;
        if (unitFlagTestPassed != 0) {
            unitFlagTestPassed = ((Unit_GetProperty(centerUnit, 8) & 0x80) != 0) ? 1 : 0;
            if (unitFlagTestPassed != 0) r4 = 1;
        }
        if (r4 != 0) {
            drawWorkspace.formattedOrderValue = Unit_GetBattleSlotProperty(centerUnit, 0x31);
            r4 = 0;
            Battle_CopyCachedUnitOrder(drawWorkspace.cachedOrderUnits, r4, 0x14);
            cachedUnitOrder = drawWorkspace.cachedOrderUnits;
            r6 = r4;
            goto c7654;
        b7644:
            { s32 cachedOrderUnit = cachedUnitOrder[r6]; if (cachedOrderUnit == centerUnit) r4++; }
            r6++;
        c7654:
            unitStripState = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
            if ((s32)r6 < (s32)unitStripState->presentation.selectedOrderPosition) goto b7644;
            drawWorkspace.formattedOrderValue = drawWorkspace.formattedOrderValue + r4;
            MI_CpuFill8(&drawWorkspace.valueFormat, 0, 0x18);
            drawWorkspace.valueFormat.formatType = 2;
            drawWorkspace.valueFormat.operand = (u8 *)&drawWorkspace.formattedOrderValue;
            Text_FormatEncodedValue(drawWorkspace.formattedValueText, &drawWorkspace.valueFormat);
            r9 = Msg_GetString(0x237b, 0, 0);
            Text_Concat(gMenuGraphicsUnitStripFormattedValueTextBuffer, r9, drawWorkspace.formattedValueText);
            /* Pass the address through a word to retain the ROM's instruction order. */
            drawWorkspace.detailTextParameters.encodedText = (u8 *)(u32)gMenuGraphicsUnitStripFormattedValueTextBuffer;
            drawWorkspace.detailTextParameters.positionX = 0xb8 - (Text_GetLineWidth(gMenuGraphicsUnitStripFormattedValueTextBuffer, 0) >> 1);
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.detailTextObjectId = Obj_CreateTileText(&drawWorkspace.detailTextParameters);
        } else {
            drawWorkspace.detailTextParameters.messageId = r6;
            Msg_GetString(r6, &drawWorkspace.detailTextParameters.encodedText, &drawWorkspace.detailTextParameters.textMetadata);
            drawWorkspace.detailTextParameters.positionX = 0xb8 - (Msg_MeasureMaxLineWidth(r6, 0) >> 1);
            {
                MenuGraphicsBufferCopyCacheEntry *cachedTextBufferEntry = MenuGraphics_FindCachedBufferCopyById(drawWorkspace.detailTextParameters.messageId);
                if (cachedTextBufferEntry != 0) drawWorkspace.detailTextParameters.suppliedTileGraphics = cachedTextBufferEntry->buffer;
                cc = Obj_CreateTileText(&drawWorkspace.detailTextParameters);
                gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.detailTextObjectId = cc;
                if (cachedTextBufferEntry == 0) {
                    ObjTileText *textObject = (ObjTileText *)Obj_FindById(cc);
                    MenuGraphics_StoreBufferCopyById(drawWorkspace.detailTextParameters.messageId, textObject->graphicsByteCount, textObject->graphicsBuffer);
                }
            }
        }
    }
L7754:
    if (drawEntryIndex == 4 && gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.statusDisplayEnabled != 0) {
        propertyIconGroupCounts = drawWorkspace.propertyIconCounts;
        propertyIconGroupCounts[0] = 0;
        propertyIconGroupCounts[1] = 0;
        propertyIconGroupCounts[2] = 0;
        propertyIconGroupCounts[3] = 0;
        r6 = 1;
        goto c78c4;
    b77a0:
        indicatorSpriteGroup = SHARED_SUB_OBJ_SPRITE_GROUPS + (r6 + 0x26);
        switch (gMenuGraphicsUnitPropertyIconStates[r6]) {
        case 0:
            MenuGraphics_DrawSubSpriteGroup(indicatorSpriteGroup, (s16)(gMenuGraphicsUnitStripPropertyIconLayout[0] + gMenuGraphicsUnitStripPropertyIconLayout[8] * drawWorkspace.propertyIconCounts[0]), gMenuGraphicsUnitStripPropertyIconLayout[1], -1, 2, -1);
            drawWorkspace.propertyIconCounts[0]++;
            break;
        case 2:
            MenuGraphics_DrawSubSpriteGroup(indicatorSpriteGroup, (s16)(gMenuGraphicsUnitStripPropertyIconLayout[4] + gMenuGraphicsUnitStripPropertyIconLayout[8] * drawWorkspace.propertyIconCounts[1]), gMenuGraphicsUnitStripPropertyIconLayout[5], -1, 2, -1);
            drawWorkspace.propertyIconCounts[1]++;
            break;
        case 3:
            MenuGraphics_DrawSubSpriteGroup(indicatorSpriteGroup, (s16)(gMenuGraphicsUnitStripPropertyIconLayout[2] + gMenuGraphicsUnitStripPropertyIconLayout[8] * drawWorkspace.propertyIconCounts[2]), gMenuGraphicsUnitStripPropertyIconLayout[3], -1, 2, -1);
            drawWorkspace.propertyIconCounts[2]++;
            break;
        case 4:
            MenuGraphics_DrawSubSpriteGroup(indicatorSpriteGroup, (s16)(gMenuGraphicsUnitStripPropertyIconLayout[6] + gMenuGraphicsUnitStripPropertyIconLayout[8] * drawWorkspace.propertyIconCounts[3]), gMenuGraphicsUnitStripPropertyIconLayout[7], -1, 2, -1);
            drawWorkspace.propertyIconCounts[3]++;
            break;
        default:
            break;
        }
        r6++;
    c78c4:
        if ((s32)r6 < 9) goto b77a0;
        if (drawWorkspace.propertyIconCounts[0] != 0 || drawWorkspace.propertyIconCounts[1] != 0 || drawWorkspace.propertyIconCounts[2] != 0 || drawWorkspace.propertyIconCounts[3] != 0) {
            MenuGraphics_DrawSubSpriteGroup(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x3a, 0x80, 0x60, -1, 2, -1);
        }
    }
    if (stripEntry->drawY >= 0xe6) goto next;
    if (drawEntryIndex == 4 && stripEntry->xStep == 0) {
        if (stripEntry->alternateSpriteVariant == 1) stripEntry->affineIndex = 5; else stripEntry->affineIndex = 1;
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentationBytes.stripDisplayMode == 2) {
            if (ClanPub_HasValueInOtherEntries(stripEntry->unit) != 0) MenuGraphics_DrawSubSpritesWithFixedPointYScale(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x4b, stripEntry->drawX, stripEntry->drawY, 5);
            if (MenuGraphics_IsUnitStripEntryFlagSet((void *)stripEntry->unit) != 0) MenuGraphics_DrawSubSpritesWithFixedPointYScale(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x4c, stripEntry->drawX, stripEntry->drawY, 5);
        } else if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentationBytes.stripDisplayMode == 1) {
            if (MenuGraphics_IsUnitStripEntryFlagSet((void *)stripEntry->unit) != 0) MenuGraphics_DrawSubSpritesWithFixedPointYScale(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x4c, stripEntry->drawX, stripEntry->drawY, 5);
        }
        MenuGraphics_DrawSubSpritesWithFixedPointYScale(unitSpriteGroup, stripEntry->drawX, stripEntry->drawY, stripEntry->affineIndex);
        goto next;
    }
    if ((drawEntryIndex == 3 && stripEntry->xStep < 0) || (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.stripState == 2 && gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.stripScrollMode == 0 && drawEntryIndex == 0)) {
        if (stripEntry->alternateSpriteVariant == 1) stripEntry->affineIndex = 6; else stripEntry->affineIndex = 2;
        Math_SubtractAndClampMinimum(
            &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.secondaryScaleFx12,
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.secondaryScaleStepFx12, 0x1000);
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentationBytes.stripDisplayMode == 2) {
            if (ClanPub_HasValueInOtherEntries(stripEntry->unit) != 0) MenuGraphics_DrawSubSpritesWithFloatYScale(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x4b, stripEntry->drawX, stripEntry->drawY, 6);
            if (MenuGraphics_IsUnitStripEntryFlagSet((void *)stripEntry->unit) != 0) MenuGraphics_DrawSubSpritesWithFloatYScale(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x4c, stripEntry->drawX, stripEntry->drawY, 6);
        } else if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentationBytes.stripDisplayMode == 1) {
            if (MenuGraphics_IsUnitStripEntryFlagSet((void *)stripEntry->unit) != 0) MenuGraphics_DrawSubSpritesWithFloatYScale(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x4c, stripEntry->drawX, stripEntry->drawY, 6);
        }
        MenuGraphics_DrawSubSpritesWithFloatYScale(unitSpriteGroup, stripEntry->drawX, stripEntry->drawY, stripEntry->affineIndex);
        goto next;
    }
    if (drawEntryIndex == 5 && stripEntry->xStep > 0) {
        if (stripEntry->alternateSpriteVariant == 1) stripEntry->affineIndex = 6; else stripEntry->affineIndex = 2;
        Math_SubtractAndClampMinimum(
            &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.secondaryScaleFx12,
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.secondaryScaleStepFx12, 0x1000);
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentationBytes.stripDisplayMode == 2) {
            if (ClanPub_HasValueInOtherEntries(stripEntry->unit) != 0) MenuGraphics_DrawSubSpritesWithFloatYScale(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x4b, stripEntry->drawX, stripEntry->drawY, 6);
            if (MenuGraphics_IsUnitStripEntryFlagSet((void *)stripEntry->unit) != 0) MenuGraphics_DrawSubSpritesWithFloatYScale(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x4c, stripEntry->drawX, stripEntry->drawY, 6);
        } else if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentationBytes.stripDisplayMode == 1) {
            if (MenuGraphics_IsUnitStripEntryFlagSet((void *)stripEntry->unit) != 0) MenuGraphics_DrawSubSpritesWithFloatYScale(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x4c, stripEntry->drawX, stripEntry->drawY, 6);
        }
        MenuGraphics_DrawSubSpritesWithFloatYScale(unitSpriteGroup, stripEntry->drawX, stripEntry->drawY, stripEntry->affineIndex);
        goto next;
    }
    if (stripEntry->affineIndex != 3 && stripEntry->affineIndex != 7) {
        if (stripEntry->alternateSpriteVariant == 1) stripEntry->affineIndex = 4; else stripEntry->affineIndex = 0;
    }
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentationBytes.stripDisplayMode == 2) {
        if (ClanPub_HasValueInOtherEntries(stripEntry->unit) != 0) MenuGraphics_DrawSubSpriteGroup(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x4b, stripEntry->drawX, stripEntry->drawY, 4, 1, -1);
        if (MenuGraphics_IsUnitStripEntryFlagSet((void *)stripEntry->unit) != 0) MenuGraphics_DrawSubSpriteGroup(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x4c, stripEntry->drawX, stripEntry->drawY, 4, 1, -1);
    } else if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentationBytes.stripDisplayMode == 1) {
        if (MenuGraphics_IsUnitStripEntryFlagSet((void *)stripEntry->unit) != 0) MenuGraphics_DrawSubSpriteGroup(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x4c, stripEntry->drawX, stripEntry->drawY, 4, 1, -1);
    }
    MenuGraphics_DrawSubSpriteGroup(unitSpriteGroup, stripEntry->drawX, stripEntry->drawY, (s8)stripEntry->affineIndex, 1, -1);
next:
    drawEntryIndex++;
cond:
    if (drawEntryIndex < 9) goto body;
after:
    if (drawWorkspace.noStripSpriteGroups != 0) {
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.stripSpriteGroupsAbsent = 1;
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.statusTextObjectId != -1)
            Obj_DestroyById(&gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.statusTextObjectId);
        MenuGraphics_ResetStatusTextCache(0);
    } else {
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.stripSpriteGroupsAbsent = 0;
    }
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.stripSpriteGroupsAbsent == 0) {
        stripMarkerState = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.marker;
        stripMarkerState->markerY += stripMarkerState->markerYStep;
        if (stripMarkerState->markerY == stripMarkerState->markerTargetY) stripMarkerState->markerYStep = 0;
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentationBytes.stripDisplayMode != 0) {
            markerSpriteData = SHARED_SUB_OBJ_SPRITE_GROUPS;
            MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x31, STRIP_MARKER_X((s16)(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition - 1)), stripMarkerState->markerY, -1, 3, -1);
            if (stripMarkerState->markerEntryCount > 1) {
                hasMoreMarkerEntries = 1;
                drawEntryIndex = 0;
                goto c7f34;
            b7e5c:
                if (stripMarkerState->markerEntryCount - 1 <= drawEntryIndex) {
                    hasMoreMarkerEntries = 0;
                    goto L7f3c;
                }
                markerIndex = (s16)(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition - 2 - drawEntryIndex);
                if (markerIndex < 0) {
                    markerIndex = (s16)(markerIndex + stripMarkerState->markerEntryCount);
                    if (stripMarkerState->markerEntryCount <= 8) {
                        MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x32, STRIP_MARKER_X(markerIndex), stripMarkerState->markerY, -1, 3, -1);
                    } else {
                        MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x34, STRIP_MARKER_X(markerIndex), stripMarkerState->markerY, -1, 3, -1);
                    }
                } else {
                    MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x32, STRIP_MARKER_X(markerIndex), stripMarkerState->markerY, -1, 3, -1);
                }
                drawEntryIndex++;
            c7f34:
                if (drawEntryIndex < 3) goto b7e5c;
            L7f3c:
                if (hasMoreMarkerEntries != 0) {
                    drawEntryIndex = 0;
                    goto c8068;
                b7f8c:
                    if (stripMarkerState->markerEntryCount - 1 <= drawEntryIndex + 3) {
                        hasMoreMarkerEntries = 0;
                        goto L8070;
                    }
                    markerIndex = (s16)(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition + drawEntryIndex);
                    if (stripMarkerState->markerEntryCount <= markerIndex) {
                        markerIndex = (s16)(markerIndex - stripMarkerState->markerEntryCount);
                        if (stripMarkerState->markerEntryCount <= 8) {
                            MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x32, STRIP_MARKER_X(markerIndex), stripMarkerState->markerY, -1, 3, -1);
                        } else {
                            MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x34, STRIP_MARKER_X(markerIndex), stripMarkerState->markerY, -1, 3, -1);
                        }
                    } else {
                        MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x32, STRIP_MARKER_X(markerIndex), stripMarkerState->markerY, -1, 3, -1);
                    }
                    drawEntryIndex++;
                c8068:
                    if (drawEntryIndex < 3) goto b7f8c;
                }
            L8070:
                if (hasMoreMarkerEntries != 0) {
                    MenuGraphicsSpriteList *edgeMarkerSpriteData;
                    edgeMarkerSpriteData = SHARED_SUB_OBJ_SPRITE_GROUPS;
                    markerIndex = (s16)(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition - 5);
                    if (markerIndex < 0) {
                        wrappedMarkerIndex = (s16)(markerIndex + stripMarkerState->markerEntryCount);
                        if (stripMarkerState->markerEntryCount <= 8) {
                            MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x32, STRIP_MARKER_X(wrappedMarkerIndex), stripMarkerState->markerY, -1, 3, -1);
                        } else {
                            MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x34, STRIP_MARKER_X(wrappedMarkerIndex), stripMarkerState->markerY, -1, 3, -1);
                        }
                    } else {
                        if (stripMarkerState->markerEntryCount <= 8) {
                            MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x32, STRIP_MARKER_X(markerIndex), stripMarkerState->markerY, -1, 3, -1);
                        } else {
                            MenuGraphics_DrawSubSpriteGroup(edgeMarkerSpriteData + 0x35, STRIP_MARKER_X(markerIndex), stripMarkerState->markerY, -1, 3, -1);
                        }
                    }
                    edgeMarkerSpriteData = SHARED_SUB_OBJ_SPRITE_GROUPS;
                    markerIndex = (s16)(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition + 3);
                    if (stripMarkerState->markerEntryCount <= markerIndex) {
                        wrappedMarkerIndex = (s16)(markerIndex - stripMarkerState->markerEntryCount);
                        if (stripMarkerState->markerEntryCount <= 8) {
                            MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x32, STRIP_MARKER_X(wrappedMarkerIndex), stripMarkerState->markerY, -1, 3, -1);
                        } else {
                            MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x34, STRIP_MARKER_X(wrappedMarkerIndex), stripMarkerState->markerY, -1, 3, -1);
                        }
                    } else {
                        if (stripMarkerState->markerEntryCount <= 8) {
                            MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x32, STRIP_MARKER_X(markerIndex), stripMarkerState->markerY, -1, 3, -1);
                        } else {
                            MenuGraphics_DrawSubSpriteGroup(edgeMarkerSpriteData + 0x33, STRIP_MARKER_X(markerIndex), stripMarkerState->markerY, -1, 3, -1);
                        }
                    }
                    if (stripMarkerState->markerEntryCount > 8) {
                        drawEntryIndex = 0;
                        goto c835c;
                    b82cc:
                        markerIndex = (s16)(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition + 4 + drawEntryIndex);
                        if (stripMarkerState->markerEntryCount <= markerIndex) markerIndex = (s16)(markerIndex - stripMarkerState->markerEntryCount);
                        if (stripMarkerState->markerEntryCount <= 8) {
                            MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x32, STRIP_MARKER_X(markerIndex), stripMarkerState->markerY, -1, 3, -1);
                        } else {
                            MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x34, STRIP_MARKER_X(markerIndex), stripMarkerState->markerY, -1, 3, -1);
                        }
                        drawEntryIndex++;
                    c835c:
                        if (drawEntryIndex < stripMarkerState->markerEntryCount - 9) goto b82cc;
                    }
                }
            }
        } else {
            drawEntryIndex = 0;
            goto c845c;
        b838c:
            {
                u32 markerVariantOffset = 0;
                if (stripMarkerState->markerFlags[drawEntryIndex].alternateMarkerSprites == 1) markerVariantOffset = 4;
                cc = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition;
                if (drawEntryIndex == cc - 5) {
                    indicatorSpriteGroup = SHARED_SUB_OBJ_SPRITE_GROUPS + (markerVariantOffset + 0x35);
                } else if (drawEntryIndex == cc - 1) {
                    if (markerVariantOffset == 0) indicatorSpriteGroup = SHARED_SUB_OBJ_SPRITE_GROUPS + 0x31; else indicatorSpriteGroup = SHARED_SUB_OBJ_SPRITE_GROUPS + 0x49;
                } else if (drawEntryIndex >= cc - 4 && drawEntryIndex <= cc + 2) {
                    indicatorSpriteGroup = SHARED_SUB_OBJ_SPRITE_GROUPS + (markerVariantOffset + 0x32);
                } else if (drawEntryIndex == cc + 3) {
                    indicatorSpriteGroup = SHARED_SUB_OBJ_SPRITE_GROUPS + (markerVariantOffset + 0x33);
                } else {
                    indicatorSpriteGroup = SHARED_SUB_OBJ_SPRITE_GROUPS + (markerVariantOffset + 0x34);
                }
            }
            MenuGraphics_DrawSubSpriteGroup(indicatorSpriteGroup, STRIP_MARKER_X(drawEntryIndex), stripMarkerState->markerY, -1, 3, -1);
            drawEntryIndex++;
        c845c:
            if (drawEntryIndex < stripMarkerState->markerEntryCount) goto b838c;
        }
    }
    drawEntryIndex = 0;
    cc = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.previewCount;
    goto c84dc;
b8480:
    previewByteOffset = drawEntryIndex * (s32)sizeof(MenuGraphicsUnitPreviewState);
    if (((MenuGraphicsUnitPreviewState *)((u8 *)gMenuGraphicsFirstUnitPreviewState + previewByteOffset))->state >= 2 && ((MenuGraphicsUnitPreviewState *)((u8 *)gMenuGraphicsFirstUnitPreviewState + previewByteOffset))->state <= 4) {
        MenuGraphics_DrawSubSpriteGroup(SHARED_SUB_OBJ_SPRITE_GROUPS + 0xd, (s16)(previewByteOffset + 0x1c), (((MenuGraphicsUnitPreviewState *)((u8 *)gMenuGraphicsFirstUnitPreviewState + previewByteOffset))->spriteYFx12 << 4) >> 16, 0, 0, -1);
        goto L84e4;
    }
    drawEntryIndex++;
c84dc:
    if (drawEntryIndex < cc) goto b8480;
L84e4:
    drawEntryIndex = 0;
    goto c854c;
b8504:
    previewByteOffset = drawEntryIndex * (s32)sizeof(MenuGraphicsUnitPreviewState);
    if (((MenuGraphicsUnitPreviewState *)((u8 *)gMenuGraphicsFirstUnitPreviewState + previewByteOffset))->state == 6) {
        MenuGraphics_DrawSubSpriteGroup(SHARED_SUB_OBJ_SPRITE_GROUPS + 0x47, (s16)(previewByteOffset + 0x1c), (((MenuGraphicsUnitPreviewState *)((u8 *)gMenuGraphicsFirstUnitPreviewState + previewByteOffset))->overlayYFx12 << 4) >> 16, -1, 2, -1);
    }
    drawEntryIndex++;
c854c:
    if (drawEntryIndex < gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.previewCount) goto b8504;
}
#pragma opt_propagation reset
#pragma opt_lifetimes reset
#pragma opt_strength_reduction reset
#undef STRIP_MARKER_X
#undef SHARED_SUB_OBJ_SPRITE_GROUPS

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
s32 MenuGraphics_ReleaseStateWhenReadsComplete(void)
{
    MenuGraphicsUnitResourceEntry *unitResourceEntry;
    MenuGraphicsUnitAnimationSlot *animationSlot;
    MenuGraphicsRetiredResourceRead *retiredRead;
    s32 i;
    if (gMenuGraphicsUnitResourceState == 0) return 1;
    i = 0;
    goto cond_a;
body_a:
    {
        unitResourceEntry = &gMenuGraphicsUnitResourceState->resources.unitResourceEntries[i];
        if (unitResourceEntry->fileEntry != 0) {
            if (FileEntry_IsDone(unitResourceEntry->fileEntry) != 0) {
            FileEntry_Close(unitResourceEntry->fileEntry);
            unitResourceEntry->fileEntry = 0;
            if (unitResourceEntry->readBuffer != 0) {
                Mem_FreeThunk((u32)unitResourceEntry->readBuffer);
                unitResourceEntry->readBuffer = 0;
            }
            } else { return 0; }
        } else if (unitResourceEntry->readBuffer != 0) {
            Mem_FreeThunk((u32)unitResourceEntry->readBuffer);
            unitResourceEntry->readBuffer = 0;
        }
    }
    i++;
cond_a:
    if (i < 0x18) goto body_a;
    i = 0;
    goto cond_b;
body_b:
    {
        animationSlot = &gMenuGraphicsUnitResourceState->animationSlots[i];
        if (animationSlot->fileEntry != 0) {
            if (FileEntry_IsDone(animationSlot->fileEntry) != 0) {
            FileEntry_Close(animationSlot->fileEntry);
            animationSlot->fileEntry = 0;
            if (animationSlot->readBuffer != 0) {
                Mem_FreeThunk((u32)animationSlot->readBuffer);
                animationSlot->readBuffer = 0;
            }
            } else { return 0; }
        } else if (animationSlot->readBuffer != 0) {
            Mem_FreeThunk((u32)animationSlot->readBuffer);
            animationSlot->readBuffer = 0;
        }
    }
    i++;
cond_b:
    if (i < 3) goto body_b;
    i = 0;
    goto cond_c;
body_c:
    {
        retiredRead = &gMenuGraphicsUnitResourceState->retiredReads[i];
        if (retiredRead->fileEntry != 0) {
            if (FileEntry_IsDone(retiredRead->fileEntry) != 0) {
            FileEntry_Close(retiredRead->fileEntry);
            retiredRead->fileEntry = 0;
            if (retiredRead->readBuffer != 0) {
                Mem_FreeThunk((u32)retiredRead->readBuffer);
                retiredRead->readBuffer = 0;
            }
            } else { return 0; }
        } else if (retiredRead->readBuffer != 0) {
            Mem_FreeThunk((u32)retiredRead->readBuffer);
            retiredRead->readBuffer = 0;
        }
    }
    i++;
cond_c:
    if (i < 0x18) goto body_c;
    ResourceHeap_Free(4, (u32)gMenuGraphicsUnitResourceState);
    gMenuGraphicsUnitResourceState = 0;
    return 1;
}
#pragma opt_lifetimes reset
#pragma opt_strength_reduction reset

#pragma opt_strength_reduction off
void MenuGraphics_InitializeState(void)
{
    u32 i;
    MenuGraphics_ReleaseStateWhenReadsComplete();
    gMenuGraphicsUnitResourceState = (MenuGraphicsUnitResourceState *)ResourceHeap_Alloc(4, 0x579c);
    MI_CpuFill8(gMenuGraphicsUnitResourceState, 0, 0x579c);
    i = 0;
    goto cond;
body:
    gMenuGraphicsUnitResourceState->resources.transferSlots[i].imageTransferByteOffset = gMenuGraphicsSharedSubObjResource5LoadPrefix.textureOffset + i * 0x280;
    gMenuGraphicsUnitResourceState->resources.transferSlots[i].paletteTransferByteOffset = gMenuGraphicsUnitStripObjPaletteResource.paletteOffset + i * 0x20 + 0xe0;
    i++;
cond:
    if (i < 9) goto body;
    gMenuGraphicsUnitResourceState->animationSlotIndex = 0;
}
#pragma opt_strength_reduction reset

#pragma opt_strength_reduction off
s32 MenuGraphics_PollCachedUnitResourceLoads(void)
{
    s32 i;
    s32 readsPending;
    MenuGraphicsUnitResourceEntry *unitResourceEntry;
    MenuGraphicsUnitTransferSlot *transferSlot;
    readsPending = 0;
    if (gMenuGraphicsUnitResourceState == 0) return readsPending;
    i = 0;
    goto cond;
body:
    unitResourceEntry = &gMenuGraphicsUnitResourceState->resources.unitResourceEntries[i];
    if (unitResourceEntry->fileEntry != 0) {
        if (MenuGraphics_PollUnitResourceRead(&unitResourceEntry->fileEntry, unitResourceEntry->sourcePalette, 0, unitResourceEntry->readBuffer) != 0) {
            transferSlot = MenuGraphics_FindUnitTransferSlot(unitResourceEntry->unitKey);
            MI_CpuCopy8(unitResourceEntry->sourcePalette, unitResourceEntry->stagedPalette, 0x20);
            unitResourceEntry->cachedPaletteEffectMode = 0;
            if (unitResourceEntry->resourceFlags.bits.useAlternateImage == 1) {
                MenuGraphics_CopyUnitImageFromReadBuffer(unitResourceEntry, &unitResourceEntry->readBuffer, 3, 1);
            } else {
                MenuGraphics_CopyUnitImageFromReadBuffer(unitResourceEntry, &unitResourceEntry->readBuffer, 0, 1);
            }
            if (transferSlot != 0) {
                MenuGraphics_QueueUnitResourceTransfers(transferSlot);
            }
        } else {
            readsPending = 1;
        }
    }
    i++;
cond:
    if (i < 0x18) goto body;
    return readsPending == 0;
}
#pragma opt_strength_reduction reset

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_loop_invariants off
void MenuGraphics_UpdateUnitStripState(void)
{
    s32 resumeIdleState;
    s32 exitMovementComplete;
    u32 h;
    MenuGraphicsUnitResourceEntry *unitResourceEntry;
    u8 allExitingSlotsReachedThreshold;
    u32 k;
    MenuGraphicsUnitListTransition *transitionContext;
    MenuGraphicsRetiredResourceRead *retiredRead;
    u8 transitionUnitSkipCount;
    s32 transitionUnitIndex;
    s32 horizontalStep;
    s32 entryIndex;
    s32 scanIndex;
    s32 exitSlotIndex;
    s32 isFirstPreviewRequest;
    u32 centerUnit;
    MenuGraphicsUnitListTransition *previewTransitionContext;
    u8 previewRequested;
    MenuGraphicsUnitStripSlot *stripSlot;
    if (MenuGraphics_PollCachedUnitResourceLoads() == 0) return;
    entryIndex = 0;
    goto cq;
bq:
    retiredRead = &gMenuGraphicsUnitResourceState->retiredReads[entryIndex];
    if (retiredRead->fileEntry != 0) {
        if (FileEntry_IsDone(retiredRead->fileEntry) != 0) {
            FileEntry_Close(retiredRead->fileEntry);
            retiredRead->fileEntry = 0;
            if (retiredRead->readBuffer != 0) {
                Mem_FreeThunk((u32)retiredRead->readBuffer);
                retiredRead->readBuffer = 0;
            }
        }
    }
    entryIndex++;
cq:
    if (entryIndex < 0x18) goto bq;
    switch (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.stripState) {
    case 0:
        return;
    case 1:
    L1:
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.unitListTransition.transitionPending != 0) {
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.stripState = 3;
            centerUnit = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[4].unit;
            scanIndex = 0;
            goto c1;
b1:
            if (centerUnit != gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.unitListTransition.transitionUnits[scanIndex]) {
                gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.centerScaleUpdateEnabled = 0;
                goto L3;
            }
            scanIndex++;
c1:
            if (scanIndex < gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.unitListTransition.transitionUnitCount) goto b1;
            centerUnit = 0;
            goto L3;
        }
        entryIndex = 0;
        goto c1b;
b1b:
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.queuedShifts[entryIndex].active != 0) {
            s32 shiftStepIndex;
            u8 shiftStepCount = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.queuedShifts[entryIndex].shiftStepCount;
            s32 shiftWeight;
            u32 shiftWeightFx12;
            shiftStepIndex = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.queuedShifts[entryIndex].shiftStepIndex;
            if (shiftStepIndex < shiftStepCount / 2) shiftWeight = shiftStepIndex + 1; else shiftWeight = shiftStepCount - shiftStepIndex;
            if (shiftStepIndex == shiftStepCount - 1) {
                gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.centerScaleUpdateEnabled = 1;
                shiftWeightFx12 = (u32)shiftWeight << 12;
            } else {
                gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.centerScaleUpdateEnabled = 0;
                shiftWeightFx12 = (u32)shiftWeight << 12;
            }
            MenuGraphics_ShiftUnitStripEntries(
                gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.queuedShifts[entryIndex].scrollMode,
                gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.queuedShifts[entryIndex].units,
                (s32)shiftWeightFx12);
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.queuedShifts[entryIndex].active = 0;
            goto L2;
        }
        entryIndex++;
c1b:
        if (entryIndex < MENU_GRAPHICS_QUEUED_UNIT_STRIP_SHIFT_COUNT) goto b1b;
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentationBytes.displayRestoreDelayCount != 0) {
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentationBytes.displayRestoreDelayCount--;
        } else if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.bit7 == 0) {
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.statusDisplayEnabled = 1;
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.unitDetailsEnabled = 1;
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.orderDigitsEnabled = 1;
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.scrollIndicatorsEnabled = 1;
        }
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.primaryScaleFx12 = 0x2000;
        MenuGraphics_UpdateUnitAnimationAndPalettes();
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.bit11 = 0;
        return;
    case 2:
    L2:
        resumeIdleState = 1;
        entryIndex = 0;
        goto c2;
b2:
        stripSlot = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[entryIndex];
        horizontalStep = stripSlot->xStep;
        if (horizontalStep == 0) {
            if (entryIndex == 4 && gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.centerScaleUpdateEnabled != 0) {
                resumeIdleState = 0;
                gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.primaryScaleFx12 += (u32)gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.primaryScaleStepFx12;
                if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.primaryScaleFx12 >= 0x2000 && gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.primaryScaleStepFx12 >= 0) {
                    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.primaryScaleStepFx12 != 0) Sound_PlayMenuEffect(8);
                    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.primaryScaleFx12 = 0x2000;
                    resumeIdleState = 1;
                    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.primaryScaleStepFx12 = 0;
                }
            }
        } else {
            resumeIdleState = 0;
            if ((s32)((u32)(stripSlot->drawX + horizontalStep - stripSlot->targetX) * (u32)(stripSlot->drawX - stripSlot->targetX)) <= 0) {
                stripSlot->drawX = stripSlot->targetX;
                stripSlot->xStep = 0;
            } else {
                stripSlot->drawX += horizontalStep;
            }
        }
        entryIndex++;
c2:
        if (entryIndex < 9) goto b2;
        if (resumeIdleState != 0) {
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.centerScaleUpdateEnabled = 1;
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.stripState = 1;
            MenuGraphics_EnableUnitAnimationAdvance();
            MenuGraphics_RefreshUnitStripFlagBits();
            goto L1;
        }
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.bit11 = 1;
        return;
    case 3:
    L3:
        transitionContext = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.unitListTransition;
        allExitingSlotsReachedThreshold = 1;
        transitionUnitIndex = 0;
        goto c3;
b3:
        h = transitionContext->transitionUnits[transitionUnitIndex];
        scanIndex = 0;
        goto c3b;
b3b:
        stripSlot = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[scanIndex];
        if (stripSlot->unit == h) {
            stripSlot->drawY += stripSlot->yVelocity;
            stripSlot->yVelocity += 1;
            if (stripSlot->drawY < 0xe8) allExitingSlotsReachedThreshold = 0;
        }
        scanIndex++;
c3b:
        if (scanIndex < 9) goto b3b;
        if (h == gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[4].unit) {
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.statusDisplayEnabled = 0;
            MenuGraphics_ClearStatusTextObject();
            MenuGraphics_ResetStatusTextCache(0);
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.unitDetailsEnabled = 0;
        }
        transitionUnitIndex++;
c3:
        if (transitionUnitIndex < transitionContext->transitionUnitCount) goto b3;
        if (allExitingSlotsReachedThreshold == 0) return;
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.archiveVariant == 1) {
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.stripState = 5;
            goto L5;
        }
    L3b:
        scanIndex = 0;
        goto c3c;
b3c:
        stripSlot = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[scanIndex];
        stripSlot->drawY = 0xb8;
        stripSlot->yVelocity = 0;
        scanIndex++;
c3c:
        if (scanIndex < 9) goto b3c;
        transitionContext = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.unitListTransition;
        scanIndex = 0;
        goto c3d;
b3d:
        h = transitionContext->transitionUnits[scanIndex];
        k = MenuGraphics_FindUnitResourceSlot(h);
        unitResourceEntry = &gMenuGraphicsUnitResourceState->resources.unitResourceEntries[MenuGraphics_FindUnitResourceBufferIndex(h)];
        if (transitionContext->unitFlags[scanIndex].enemySide == 1
            || transitionContext->unitFlags[scanIndex].guest == 1) {
            if (transitionContext->unitFlags[scanIndex].unitFlag9 == 0) unitResourceEntry->unitKey = 0;
        }
        unitResourceEntry->resourceFlags.packed |= 4;
        if (k != 0) MenuGraphics_ResetUnitResourceSlot(k);
        scanIndex++;
c3d:
        if (scanIndex < transitionContext->transitionUnitCount) goto b3d;
        scanIndex = 0;
        goto c3e;
b3e:
        if (Array_ContainsPointer(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[scanIndex].unit, transitionContext->replacementUnits, 9) == 0) {
            MenuGraphics_ReleaseUnitTransferSlot(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[scanIndex].unit);
        }
        scanIndex++;
c3e:
        if (scanIndex < 9) goto b3e;
        MenuGraphics_EnsureUnitStripTransfers(transitionContext->replacementUnits);
        transitionUnitSkipCount = 0;
        scanIndex = 0;
        goto c3f;
b3f:
        stripSlot = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[scanIndex];
        if (scanIndex < 4) {
            stripSlot->unit = 0;
        } else {
            transitionUnitIndex = 0;
            goto c3g;
b3g:
            k = transitionContext->transitionUnits[transitionUnitIndex];
            h = transitionUnitSkipCount + scanIndex;
            if ((s32)h < 9) {
                { u32 shiftedSlotUnit = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[h].unit; if (shiftedSlotUnit == k) transitionUnitSkipCount = transitionUnitSkipCount + 1; }
            }
            transitionUnitIndex++;
c3g:
            if (transitionUnitIndex < transitionContext->transitionUnitCount) goto b3g;
            stripSlot->unit = transitionContext->replacementUnits[scanIndex];
            stripSlot->alternateSpriteVariant = (Unit_GetProperty(stripSlot->unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0;
            stripSlot->drawX = gMenuGraphicsUnitStripFirstSlotX[scanIndex + transitionUnitSkipCount];
            stripSlot->targetX = gMenuGraphicsUnitStripFirstSlotX[scanIndex];
            if (scanIndex == 4) {
                stripSlot->xStep = FX_DivS32((stripSlot->targetX - stripSlot->drawX) * 2, 10);
            } else {
                stripSlot->xStep = FX_DivS32(stripSlot->targetX - stripSlot->drawX, 10);
            }
            stripSlot->affineIndex = 0;
            MenuGraphics_RebuildUnitStatusIconSelection(&stripSlot->statusIcons, stripSlot->unit);
        }
        scanIndex++;
c3f:
        if (scanIndex < 9) goto b3f;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.stripState = 2;
        transitionContext->transitionPending = 0;
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.centerScaleUpdateEnabled != 0) {
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.primaryScaleFx12 = 0x1000;
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.primaryScaleStepFx12 = 0x500;
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.secondaryScaleFx12 = 0x2000;
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.secondaryScaleStepFx12 = 0x200;
        }
        MenuGraphics_RefreshUnitStripFlagBits();
        return;
    case 4:
        exitMovementComplete = 1;
        exitSlotIndex = 0;
        goto c4;
b4:
        stripSlot = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[exitSlotIndex];
        if (stripSlot->xStep != 0) {
            exitMovementComplete = 0;
            if ((s32)((u32)(stripSlot->drawX + stripSlot->xStep - stripSlot->targetX) * (u32)(stripSlot->drawX - stripSlot->targetX)) <= 0) {
                stripSlot->drawX = stripSlot->targetX;
                stripSlot->xStep = 0;
            } else {
                stripSlot->drawX += stripSlot->xStep;
            }
        }
        exitSlotIndex++;
c4:
        if (exitSlotIndex < 9) goto b4;
        if (exitMovementComplete != 0) {
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.centerScaleUpdateEnabled = 1;
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.stripState = 0;
            gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState = 6;
            MI_CpuFill8(&gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix, 0, 0x1b0);
            MenuGraphics_ReleaseStateWhenReadsComplete();
            MenuGraphics_InitializeState();
        }
        MenuGraphics_ClearStatusTextObject();
        return;
    case 5:
    L5:
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.previewTaskHandle == 0) {
            previewTransitionContext = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.unitListTransition;
            previewRequested = 0;
            isFirstPreviewRequest = 1;
            transitionUnitIndex = 0;
            goto c5;
b5:
            h = previewTransitionContext->transitionUnits[transitionUnitIndex];
            if (previewTransitionContext->unitFlags[transitionUnitIndex].enemySide == 0
                && previewTransitionContext->unitFlags[transitionUnitIndex].guest == 0
                && previewTransitionContext->unitFlags[transitionUnitIndex].unitFlag9 == 0
                && previewTransitionContext->unitFlags[transitionUnitIndex].previewEnabled == 1
                && previewTransitionContext->unitFlags[transitionUnitIndex].knockedOut == 1) {
                MenuGraphics_AppendUnitPreview(h, isFirstPreviewRequest);
                previewRequested = 1;
                isFirstPreviewRequest = 0;
            }
            transitionUnitIndex++;
c5:
            if (transitionUnitIndex < previewTransitionContext->transitionUnitCount) goto b5;
            if (previewRequested == 0) goto L3b;
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.previewTaskHandle = Task_Create(3, (u32)MenuGraphics_RunMirroredUnitPreviewSequence, 0x2000, 0xaf);
            gMenuGraphicsSubDisplayTransitionOffsetX.mirroredPreviewSequenceComplete = 0;
        }
        if (gMenuGraphicsSubDisplayTransitionOffsetX.mirroredPreviewSequenceComplete == 0) return;
        *(TaskRecord *volatile *)&gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.previewTaskHandle = 0;
        goto L3b;
    }
}
#pragma opt_loop_invariants reset
#pragma opt_propagation reset
#pragma opt_lifetimes reset
#pragma opt_strength_reduction reset

void MenuGraphics_QueueSubBg1TilePairUpdateFromBuffers(void)
{
    TransferQueue_Push(0x19, 0x59e,
        (u32)&gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.tensDigitTileIndex, 2);
    TransferQueue_Push(0x19, 0x5a0,
        (u32)&gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.onesDigitTileIndex, 2);
}

void MenuGraphics_UpdateTwoDigitTileIndices(s32 forceUpdate)
{
    u32 tileAttributeBits = 0xf000;
    u32 tensDigit, onesDigit;
    tensDigit = FX_DivS32(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition, 10) & 0xff;
    onesDigit = FX_ModS32(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition, 10) & 0xff;
    if (forceUpdate == 0) {
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition == gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.lastDigitOrderPosition) return;
    }
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.archiveVariant != 0) tileAttributeBits = 0xe000;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.lastDigitOrderPosition = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.tensDigitTileIndex = tileAttributeBits | (gMenuGraphicsSubDigitCharacterResource.characterOffset + tensDigit * 2);
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.onesDigitTileIndex = tileAttributeBits | (gMenuGraphicsSubDigitCharacterResource.characterOffset + onesDigit * 2);
}

void MenuGraphics_QueueSubBg1TilePairUpdate(void)
{
    if (gMenuGraphicsSubDisplayTransitionOffsetX.subBg1TileValueBuffer == 0) return;
    TransferQueue_Push(0x19, 0x59e, gMenuGraphicsSubDisplayTransitionOffsetX.subBg1TileValueBuffer, 2);
    TransferQueue_Push(0x19, 0x5a0, gMenuGraphicsSubDisplayTransitionOffsetX.subBg1TileValueBuffer, 2);
}

void MenuGraphics_BeginSubResourcePositionLoad(void)
{
    char path[0x40];
    u32 fileSize;
    MI_CpuFill8(&gMenuGraphicsSubResourcePositionLoadState, 0, 8);
    OS_SPrintf(path, gMenuSubResPosLoadPathFmt, Language_GetResourceCode());
    gMenuGraphicsSubResourcePositionLoadState.fileEntry = FileEntry_Open((u32)path);
    fileSize = FileEntry_GetSize(gMenuGraphicsSubResourcePositionLoadState.fileEntry);
    gMenuGraphicsSubResourcePositionLoadState.loadBuffer = (u32 *)Mem_AllocSigned(5, fileSize);
    FileEntry_StartRead(gMenuGraphicsSubResourcePositionLoadState.fileEntry, (u32)gMenuGraphicsSubResourcePositionLoadState.loadBuffer, fileSize);
}

void MenuGraphics_ClearSubResourcePositionLoad(void)
{
    if (gMenuGraphicsSubResourcePositionLoadState.loadBuffer != 0) {
        Mem_FreeThunk((u32)gMenuGraphicsSubResourcePositionLoadState.loadBuffer);
        gMenuGraphicsSubResourcePositionLoadState.loadBuffer = 0;
    }
    if (gMenuGraphicsSubResourcePositionLoadState.fileEntry == 0) return;
    FileEntry_Close(gMenuGraphicsSubResourcePositionLoadState.fileEntry);
    gMenuGraphicsSubResourcePositionLoadState.fileEntry = 0;
}

#pragma opt_common_subs off
#pragma opt_loop_invariants off
#pragma opt_propagation off
s32 MenuGraphics_PollSubResourcePositionLoad(void)
{
    u32 headerWords[4];
    s32 headerWordIndex;
    MenuGraphicsPositionLoadState *loadState = &gMenuGraphicsSubResourcePositionLoadState;
    if (loadState->fileEntry == 0 || loadState->loadBuffer == 0) return 1;
    if (FileEntry_IsDone(loadState->fileEntry) != 0) {
        headerWordIndex = 0;
        goto cond;
body:
        headerWords[headerWordIndex] = gMenuGraphicsSubResourcePositionLoadState.loadBuffer[headerWordIndex];
        headerWordIndex++;
cond:
        if (headerWordIndex < 4) goto body;
        { u32 propertyIconDataOffset = headerWords[2] + (headerWords[0] + headerWords[1]) + 0x10; MI_CpuCopy8((void *)((u32)gMenuGraphicsSubResourcePositionLoadState.loadBuffer + propertyIconDataOffset), gMenuGraphicsUnitStripPropertyIconLayout, headerWords[3]); }
        MenuGraphics_ClearSubResourcePositionLoad();
        return 1;
    }
    return 0;
}
#pragma opt_common_subs reset
#pragma opt_loop_invariants reset
#pragma opt_propagation reset

void MenuGraphics_BeginSharedSubResourceLoads(void)
{
    MI_CpuFill8(&gMenuGraphicsSharedSubBgPaletteResource, 0, sizeof(gMenuGraphicsSharedSubBgPaletteResource));
    gMenuGraphicsSharedSubBgPaletteResource.paletteOffset = -1;
    gMenuGraphicsSharedSubBgPaletteResource.heapId = 5;
    MI_CpuFill8(&gMenuGraphicsSharedSubBg0CharacterResource, 0, sizeof(gMenuGraphicsSharedSubBg0CharacterResource));
    gMenuGraphicsSharedSubBg0CharacterResource.characterOffset = -1;
    gMenuGraphicsSharedSubBg0CharacterResource.allocByCategory = 1;
    MI_CpuFill8(&gMenuGraphicsSharedSubBg0TilemapResource, 0, sizeof(gMenuGraphicsSharedSubBg0TilemapResource));
    gMenuGraphicsSharedSubBg0TilemapResource.screenOffset = -1;
    gMenuGraphicsSharedSubBg0TilemapResource.heapId = 5;
    MI_CpuFill8(&gMenuGraphicsTilemapTemplateLoadState, 0, sizeof(gMenuGraphicsTilemapTemplateLoadState));
    gMenuGraphicsTilemapTemplateLoadState.screenOffset = -1;
    gMenuGraphicsTilemapTemplateLoadState.heapId = 5;
    MI_CpuFill8(&gMenuGraphicsSharedSubBg0TilemapResource6, 0, sizeof(gMenuGraphicsSharedSubBg0TilemapResource6));
    gMenuGraphicsSharedSubBg0TilemapResource6.screenOffset = -1;
    gMenuGraphicsSharedSubBg0TilemapResource6.heapId = 5;
    MI_CpuFill8(&gMenuGraphicsSubDigitCharacterResource, 0, sizeof(gMenuGraphicsSubDigitCharacterResource));
    gMenuGraphicsSubDigitCharacterResource.characterOffset = -1;
    MI_CpuFill8(&gMenuGraphicsUnitStripObjPaletteResource, 0, sizeof(gMenuGraphicsUnitStripObjPaletteResource));
    gMenuGraphicsUnitStripObjPaletteResource.paletteOffset = -1;
    gMenuGraphicsUnitStripObjPaletteResource.heapId = 5;
    if (gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState != 0xd) gMenuGraphicsUnitStripObjPaletteResource.flags |= 1;
    gMenuGraphicsUnitStripObjPaletteResource.heapId = 5;
    MI_CpuFill8(&gMenuGraphicsSharedSubObjPaletteResource7, 0, sizeof(gMenuGraphicsSharedSubObjPaletteResource7));
    gMenuGraphicsSharedSubObjPaletteResource7.paletteOffset = -1;
    gMenuGraphicsSharedSubObjPaletteResource7.heapId = 5;
    gMenuGraphicsSharedSubObjPaletteResource7.flags |= 1;
    gMenuGraphicsSharedSubObjPaletteResource7.heapId = 5;
    MI_CpuFill8(&gMenuGraphicsSharedSubObjResource5LoadPrefix, 0, sizeof(gMenuGraphicsSharedSubObjResource5LoadPrefix));
    gMenuGraphicsSharedSubObjResource5LoadPrefix.textureOffset = -1;
    gMenuGraphicsSharedSubObjResource5LoadPrefix.heapId = 5;
    if (gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState != 0xd) gMenuGraphicsSharedSubObjResource5LoadPrefix.flags |= 1;
    gMenuGraphicsSharedSubObjResource5LoadPrefix.heapId = 5;
    MI_CpuFill8(&gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load, 0, sizeof(gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load));
    gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load.textureOffset = -1;
    gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load.heapId = 5;
    gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load.flags |= 1;
    gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load.heapId = 5;
    MenuGraphics_BeginResourceLoad(&gMenuGraphicsSharedSubBgPaletteResource, 0, 2);
    MenuGraphics_BeginResourceLoad(&gMenuGraphicsSharedSubBg0CharacterResource, 1, 2);
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.archiveVariant == 0) {
        MenuGraphics_BeginResourceLoad(&gMenuGraphicsSharedSubBg0TilemapResource, 2, 2);
    } else {
        MenuGraphics_BeginResourceLoad(&gMenuGraphicsSharedSubBg0TilemapResource, 9, 2);
    }
    MenuGraphics_BeginResourceLoad(&gMenuGraphicsTilemapTemplateLoadState, 3, 2);
    if (gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState != 0xc && gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState != 0xd) {
        MenuGraphics_BeginResourceLoad(&gMenuGraphicsSharedSubBg0TilemapResource6, 6, 2);
    }
    MenuGraphics_BeginResourceLoad(&gMenuGraphicsSubDigitCharacterResource, 1, 2);
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.archiveVariant == 0) {
        MenuGraphics_BeginResourceLoad(&gMenuGraphicsUnitStripObjPaletteResource, 4, 2);
    } else {
        MenuGraphics_BeginResourceLoad(&gMenuGraphicsUnitStripObjPaletteResource, 0xa, 2);
    }
    if (gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState != 0xd) {
        MenuGraphics_BeginResourceLoad(&gMenuGraphicsSharedSubObjPaletteResource7, 7, 2);
    }
    MenuGraphics_BeginResourceLoad(&gMenuGraphicsSharedSubObjResource5LoadPrefix, 5, 2);
    if (gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState != 0xd) {
        MenuGraphics_BeginResourceLoad(&gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load, 8, 2);
    }
    MenuGraphics_BeginSubResourcePositionLoad();
}

void MenuGraphics_EnableAndLoadSharedSubResources(void)
{
    gMenuGraphicsSubDisplayTransitionOffsetX.sharedSubResourcesEnabled = 1;
    MenuGraphics_BeginSharedSubResourceLoads();
}

void MenuGraphics_ReleaseSharedSubResources(void)
{
    s32 characterOffset;
    MenuGraphics_ReleaseSubBgPalette(&gMenuGraphicsSharedSubBgPaletteResource, 1);
    MenuGraphics_ReleaseSubBgCharacters(&gMenuGraphicsSharedSubBg0CharacterResource, 0, 1);
    MenuGraphics_ReleaseSubBgTilemap(&gMenuGraphicsSharedSubBg0TilemapResource, 0, 1);
    MenuGraphics_ReleaseSubBgTilemap(&gMenuGraphicsTilemapTemplateLoadState, 0, 1);
    MenuGraphics_ReleaseSubBgTilemap(&gMenuGraphicsSharedSubBg0TilemapResource6, 0, 1);
    characterOffset = gMenuGraphicsSubDigitCharacterResource.characterOffset;
    if (characterOffset != -1) {
        SubBgChar_FreeTiles(1, (u16)characterOffset);
        gMenuGraphicsSubDigitCharacterResource.characterOffset = -1;
    }
    if (gMenuGraphicsSubDigitCharacterResource.characterData != 0) {
        Mem_FreeThunk((u32)gMenuGraphicsSubDigitCharacterResource.characterData);
        gMenuGraphicsSubDigitCharacterResource.characterData = 0;
    }
    MenuGraphics_ReleaseSubObjPalette(&gMenuGraphicsUnitStripObjPaletteResource, 1);
    MenuGraphics_ReleaseSubObjPalette(&gMenuGraphicsSharedSubObjPaletteResource7, 1);
    MenuGraphics_ReleaseSprites(&gMenuGraphicsSharedSubObjResource5LoadPrefix, 1);
    MenuGraphics_ReleaseSprites(&gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load, 1);
    MenuGraphics_ClearSubResourcePositionLoad();
}

s32 MenuGraphics_RequestSharedSubDisplayRelease(void)
{
    gMenuGraphicsSubDisplayTransitionOffsetX.sharedSubResourcesEnabled = 0;
    MenuGraphics_ReleaseSharedSubResources();
    return MenuGraphics_ReleaseStateWhenReadsComplete();
}

void MenuGraphics_LoadUnitArchiveIndex(void)
{
    FileEntrySlot *fileEntry;
    u32 fileSize;
    fileEntry = FileEntry_Open((u32)gAtlRomIndexPath);
    fileSize = FileEntry_GetSize(fileEntry);
    gMenuGraphicsSubDisplayTransitionOffsetX.unitArchiveIndexAddress = Mem_AllocFromHeap(0, fileSize, 6, 0);
    FileEntry_ReadBlocking(fileEntry, gMenuGraphicsSubDisplayTransitionOffsetX.unitArchiveIndexAddress, fileSize);
    FileEntry_Close(fileEntry);
}

u8 MenuGraphics_PrepareSubDisplayForMenu(s32 skipFadeOut)
{
    u16 *tileValueBuffer;
    if (skipFadeOut == 0) {
        if (gMenuGraphicsLowerSubDisplayTextObjectId.menuPreparationFadeStartPending != 0) {
            if (Graphics_GetScreenBlendBrightness(2) <= 0) {
                Graphics_FadeToBlack(2, 0x1e);
            }
            gMenuGraphicsLowerSubDisplayTextObjectId.menuPreparationFadeStartPending = 0;
        }
        if (Graphics_IsScreenFadeComplete(2) == 0) return 0;
        MenuGraphics_StopSceneTask();
    } else {
        gMenuGraphicsLowerSubDisplayTextObjectId.menuPreparationFadeStartPending = 0;
    }
    gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState = 0;
    gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetX = 0;
    gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetY = 0;
    gMenuGraphicsSubDisplayTransitionOffsetX.mirroredPreviewSequenceComplete = 0;
    Bg_ConfigureSubLayout(0);
    MenuGraphics_ResetSubDisplay();
    MenuGraphics_InitializeUnitStripState();
    gMenuGraphicsLowerSubDisplayTextObjectId.messageLineTextObjectId = -1;
    gMenuGraphicsLowerSubDisplayTextObjectId.upperLabelTextObjectId = -1;
    gMenuGraphicsLowerSubDisplayTextObjectId.lowerTextObjectId = -1;
    tileValueBuffer = (u16 *)ResourceHeap_Alloc(4, 2);
    gMenuGraphicsSubDisplayTransitionOffsetX.subBg1TileValueBuffer = (u32)tileValueBuffer;
    *tileValueBuffer = 0;
    gMenuGraphicsSubDisplayTransitionOffsetX.sharedSubResourcesEnabled = 0;
    return gMenuGraphicsLowerSubDisplayTextObjectId.menuPreparationFadeStartPending = 1;
}

s32 MenuGraphics_PrepareSharedSubDisplayResources(void)
{
    if (MenuGraphics_PrepareSubDisplayForMenu(0) == 0) return 0;
    MenuGraphics_EnableAndLoadSharedSubResources();
    return 1;
}

s32 MenuGraphics_BeginSharedSubDisplaySetup(void)
{
    gMenuGraphicsSubDisplayTransitionOffsetX.sharedSubDisplaySetupRequested = 1;
    if (gMenuGraphicsSubDisplayTransitionOffsetX.sharedSubResourcesEnabled != 0) return 1;
    if (MenuGraphics_PrepareSubDisplayForMenu(0) == 0) return 0;
    gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState = 0xd;
    MenuGraphics_EnableAndLoadSharedSubResources();
    return 1;
}

void MenuGraphics_RunSubDisplaySetupTask(SubDisplaySetupTaskPrefixView *setupTask)
{
    u32 collectedUnits[6];
    s32 unitIndex;
    s32 upperMessageGroupLoadedHere, lowerMessageGroupLoadedHere;
    u32 mirroredImageBufferAddress, mirroredPaletteBufferAddress;
goto c1;
b1: setupTask->yieldCallback(1);
c1: if (MenuGraphics_PrepareSubDisplayForMenu(1) == 0) goto b1;
    gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState = 0xc;
    if (gMenuGraphicsSubDisplaySetupStateStorage.flags.bits.useMirroredUnitPreviews == 1) {
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.archiveVariant = 1;
        MenuGraphics_ClearUnitPreviewEntries();
    }
    MenuGraphics_EnableAndLoadSharedSubResources();
goto c2;
b2: setupTask->yieldCallback(1);
c2: if (MenuGraphics_FinishAndUploadSharedResourcesThunk() == 0) goto b2;
    MenuGraphics_StartSubDisplayMessageTransition(0);
    upperMessageGroupLoadedHere = Msg_LoadGroup(5, 0xe, 1);
    lowerMessageGroupLoadedHere = Msg_LoadGroup(5, 0xf, 1);
goto c3;
b3: setupTask->yieldCallback(1);
c3: if (MsgGroup_GetLoadState(0xe) != 2) goto b3;
goto c4;
b4: setupTask->yieldCallback(1);
c4: if (MsgGroup_GetLoadState(0xf) != 2) goto b4;
    { SubDisplaySetupRequestStateView *upperTextSetupState = &gMenuGraphicsSubDisplaySetupStateStorage; if (upperTextSetupState->upperTextMessageId != 0 && upperTextSetupState->flags.bits.useMirroredUnitPreviews == 0) MenuGraphics_StartUpperSubDisplayTextTransition(upperTextSetupState->upperTextMessageId); }
    if (upperMessageGroupLoadedHere != 0) MsgGroup_Unload(0xe);
    { SubDisplaySetupRequestStateView *lowerTextSetupState = &gMenuGraphicsSubDisplaySetupStateStorage; u32 lowerTextMessageId = lowerTextSetupState->lowerTextMessageId; if (lowerTextMessageId != 0 && lowerTextSetupState->flags.bits.useMirroredUnitPreviews == 0) MenuGraphics_StartLowerSubDisplayTextTransition(lowerTextMessageId); }
    if (lowerMessageGroupLoadedHere != 0) MsgGroup_Unload(0xf);
    if (gMenuGraphicsSubDisplaySetupStateStorage.flags.bits.useBattleOrderUnitStrip == 1) {
goto c5;
b5: setupTask->yieldCallback(1);
c5: if (MenuGraphics_InitializeBattleOrderUnitStrip() == 0) goto b5;
    } else {
goto c6;
b6: setupTask->yieldCallback(1);
c6: if (MenuGraphics_InitializeCollectedUnitStrip() == 0) goto b6;
    }
    if (gMenuGraphicsSubDisplaySetupStateStorage.flags.bits.useMirroredUnitPreviews == 1) {
goto c7;
b7: setupTask->yieldCallback(1);
c7: if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.stripState != 1) goto b7;
        Bg_SetSubScroll(2, -4, 0);
        UnitList_CollectUnits(2, 0, collectedUnits, 6);
        unitIndex = 0;
        goto ci;
bi:
        if (collectedUnits[unitIndex] != 0) MenuGraphics_BeginUnitBg2ImageLoad(collectedUnits[unitIndex]);
        unitIndex++;
ci:
        if (unitIndex < 6) goto bi;
        mirroredImageBufferAddress = Mem_AllocSigned(5, 0xf00);
        mirroredPaletteBufferAddress = Mem_AllocSigned(5, 0xc0);
goto c8;
b8: setupTask->yieldCallback(1);
c8: if (MenuGraphics_FinishMirroredUnitBg2Images(mirroredImageBufferAddress, mirroredPaletteBufferAddress) == 0) goto b8;
        Mem_FreeThunk(mirroredImageBufferAddress);
        Mem_FreeThunk(mirroredPaletteBufferAddress);
    }
    Graphics_RequestBlackModeFadeIn(2, 0x1e);
    if (Graphics_IsScreenFadeComplete(2) == 0) setupTask->yieldCallback(1);
    gMenuGraphicsSubDisplaySetupStateStorage.flags.bits.setupTaskComplete = 1;
}

s32 MenuGraphics_StartSubDisplaySetupTask(s32 useBattleOrderUnitStrip, s32 useMirroredUnitPreviews, u16 upperTextMessageId, u16 lowerTextMessageId)
{
    MI_CpuFill8(&gMenuGraphicsSubDisplaySetupStateStorage, 0, 6);
    if (useBattleOrderUnitStrip != 0) gMenuGraphicsSubDisplaySetupStateStorage.flags.packedFlags |= 4;
    if (useMirroredUnitPreviews != 0) gMenuGraphicsSubDisplaySetupStateStorage.flags.packedFlags |= 2;
    gMenuGraphicsSubDisplaySetupStateStorage.upperTextMessageId = upperTextMessageId;
    gMenuGraphicsSubDisplaySetupStateStorage.lowerTextMessageId = lowerTextMessageId;
    return (s32)Task_Create(3, (u32)MenuGraphics_RunSubDisplaySetupTask, 0x1000, 0xaf);
}

s32 MenuGraphics_IsSubDisplaySetupTaskComplete(void)
{
    if (gMenuGraphicsSubDisplaySetupStateStorage.flags.bits.setupTaskComplete == 1) return 1;
    return 0;
}

s32 MenuGraphics_FinishAndUploadSharedResources(void)
{
    s32 allLoaded = 1;
    if (gMenuGraphicsSubDisplayTransitionOffsetX.sharedSubResourcesEnabled == 0) return 0;
    if (MenuGraphics_FinishResourceLoad(&gMenuGraphicsSharedSubBgPaletteResource) == 0) allLoaded = 0;
    else MenuGraphics_UploadSubBgPalette(&gMenuGraphicsSharedSubBgPaletteResource);
    if (MenuGraphics_FinishCharacterLoad(&gMenuGraphicsSharedSubBg0CharacterResource) == 0) allLoaded = 0;
    else MenuGraphics_UploadSubBgCharacters(&gMenuGraphicsSharedSubBg0CharacterResource, 0);
    if (gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState != 0xc && gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState != 0xd) {
        if (MenuGraphics_FinishTilemapLoad(&gMenuGraphicsSharedSubBg0TilemapResource6) == 0) allLoaded = 0;
        else MenuGraphics_UploadSubBgTilemap(&gMenuGraphicsSharedSubBg0TilemapResource6, 0);
        if (MenuGraphics_FinishTilemapLoad(&gMenuGraphicsSharedSubBg0TilemapResource) == 0) allLoaded = 0;
    } else {
        if (MenuGraphics_FinishTilemapLoad(&gMenuGraphicsSharedSubBg0TilemapResource) == 0) allLoaded = 0;
        else MenuGraphics_UploadSubBgTilemap(&gMenuGraphicsSharedSubBg0TilemapResource, 0);
    }
    if (MenuGraphics_FinishTilemapLoad(&gMenuGraphicsTilemapTemplateLoadState) != 0) {
        if (gMenuGraphicsTilemapTemplateLoadState.tilemapData != 0) {
            MI_CpuCopy8((void *)gMenuGraphicsTilemapTemplateLoadState.tilemapData, gMenuGraphicsUpperSubDisplayTextTilemapBackup, 0x180);
            MI_CpuCopy8((void *)(gMenuGraphicsTilemapTemplateLoadState.tilemapData + 0x1c0), gMenuGraphicsLowerSubDisplayTextTilemapBackup, 0x100);
            MenuGraphics_ReleaseSubBgTilemap(&gMenuGraphicsTilemapTemplateLoadState, 0, 0);
        }
    } else {
        allLoaded = 0;
    }
    if (MenuGraphics_FinishCharacterLoad(&gMenuGraphicsSubDigitCharacterResource) != 0) {
        if (gMenuGraphicsSubDigitCharacterResource.characterOffset == -1) {
            gMenuGraphicsSubDigitCharacterResource.characterOffset = SubBgChar_AllocTiles(1, 0x14);
            DC_FlushRange((const void *)(gMenuGraphicsSubDigitCharacterResource.characterData + 0x2000), 0x280);
            GXS_LoadBG1Char((void *)(gMenuGraphicsSubDigitCharacterResource.characterData + 0x2000), gMenuGraphicsSubDigitCharacterResource.characterOffset << 5, 0x280);
            Mem_FreeThunk((u32)gMenuGraphicsSubDigitCharacterResource.characterData);
            gMenuGraphicsSubDigitCharacterResource.characterData = 0;
        }
    } else {
        allLoaded = 0;
    }
    if (gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState != 0xc && gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState != 0xd) {
        if (MenuGraphics_FinishResourceLoad(&gMenuGraphicsSharedSubObjPaletteResource7) == 0) allLoaded = 0;
        else MenuGraphics_UploadSubObjPalette(&gMenuGraphicsSharedSubObjPaletteResource7);
        if (MenuGraphics_FinishResourceLoad(&gMenuGraphicsUnitStripObjPaletteResource) == 0) allLoaded = 0;
    } else {
        if (MenuGraphics_FinishResourceLoad(&gMenuGraphicsUnitStripObjPaletteResource) == 0) allLoaded = 0;
        else MenuGraphics_UploadSubObjPalette(&gMenuGraphicsUnitStripObjPaletteResource);
        if (gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 0xc) {
            if (MenuGraphics_FinishResourceLoad(&gMenuGraphicsSharedSubObjPaletteResource7) == 0) allLoaded = 0;
        }
    }
    if (gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState != 0xc && gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState != 0xd) {
        if (MenuGraphics_FinishSpriteLoad(&gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load) == 0) allLoaded = 0;
        else MenuGraphics_UploadSubObjTextures(&gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load);
        if (MenuGraphics_FinishSpriteLoad(&gMenuGraphicsSharedSubObjResource5LoadPrefix) == 0) allLoaded = 0;
    } else {
        if (MenuGraphics_FinishSpriteLoad(&gMenuGraphicsSharedSubObjResource5LoadPrefix) == 0) allLoaded = 0;
        else MenuGraphics_UploadSubObjTextures(&gMenuGraphicsSharedSubObjResource5LoadPrefix);
        if (gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 0xc) {
            if (MenuGraphics_FinishSpriteLoad(&gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load) == 0) allLoaded = 0;
        }
    }
    if (MenuGraphics_PollSubResourcePositionLoad() == 0) allLoaded = 0;
    return allLoaded;
}

s32 MenuGraphics_PollSharedResourceFadeIn(void)
{
    s32 resourcesReady = MenuGraphics_FinishAndUploadSharedResources();
    if (resourcesReady != 0 && gMenuGraphicsLowerSubDisplayTextObjectId.sharedResourceFadeStartPending != 0) {
        if (Graphics_GetScreenBlendBrightness(2) <= 0) {
            Graphics_RequestBlackModeFadeIn(2, 0x1e);
        } else {
            Graphics_RequestWhiteModeFadeIn(2, 0x1e);
        }
        resourcesReady = 0;
        gMenuGraphicsLowerSubDisplayTextObjectId.sharedResourceFadeStartPending = resourcesReady;
    }
    if (resourcesReady != 0) {
        if (Graphics_IsScreenFadeComplete(2) != 0) {
            if (gMenuGraphicsLowerSubDisplayTextObjectId.sharedResourceFadeStartPending == 0) {
                gMenuGraphicsLowerSubDisplayTextObjectId.sharedResourceFadeStartPending = 1;
                return 1;
            }
        }
    }
    return 0;
}

s32 MenuGraphics_FinishAndUploadSharedResourcesThunk(void)
{
    return MenuGraphics_FinishAndUploadSharedResources();
}

void MenuGraphics_UploadStagedSubBgTilemap(void)
{
    MenuGraphics_ReleaseSubBgTilemap(&gMenuGraphicsSharedSubBg0TilemapResource6, 0, 0);
    gMenuGraphicsSharedSubBg0TilemapResource.screenOffset = 0;
    DC_FlushRange((const void *)gMenuGraphicsSharedSubBg0TilemapResource.tilemapData, gMenuGraphicsSharedSubBg0TilemapResource.tilemapByteCount);
    GXS_LoadBG0Scr((u32)gMenuGraphicsSharedSubBg0TilemapResource.tilemapData, gMenuGraphicsSharedSubBg0TilemapResource.screenOffset, gMenuGraphicsSharedSubBg0TilemapResource.tilemapByteCount);
    Mem_FreeThunk((u32)gMenuGraphicsSharedSubBg0TilemapResource.tilemapData);
    gMenuGraphicsSharedSubBg0TilemapResource.tilemapData = 0;
}
