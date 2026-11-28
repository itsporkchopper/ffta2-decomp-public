#pragma opt_lifetimes off
#pragma opt_strength_reduction off
#include "types.h"

extern struct { u8 f0, f1; u8 pad_a[2]; u16 itemId; } gItemInfoState;
extern struct { s16 h[0x60]; } gItemInfoViewLayoutPrefix;
typedef struct { u16 a, b; u8 c, d; u8 e[2]; } SpriteListEntryAccess;
extern struct { u8 pad[0xc]; SpriteListEntryAccess *spriteLists; } gItemInfoSpriteLoad;
extern u32 gItemInfoDetailTextHandles[];
extern u16 gItemInfoDetailCachedMessageIds[];
extern s16 gItemInfoItemProgressYsAndAbilityIconX[];
extern s16 gItemInfoItemAbilityIconYPositions[];
extern s16 gItemInfoItemLearningTextYsAndProgressX[];
typedef struct { u8 progressPointerBytes[4]; u16 abilityId; u8 p6; u8 progressDisplaySuppressed; u8 hasProgressPointer; u8 jobLabelId; u8 learningLimit; u8 packedProgress; } ItemAbilityLearningRowAccess;

extern u8 *ItemData_GetRecord(u32 itemId);
extern void SubOam_ClearRange(s32 firstOamIndex, s32 lastOamIndex);
extern void ItemInfo_DrawNumber(s32 signedMode, s32 value, s32 maxDigits, s32 rightX, s32 yPosition, s32 digitSpacing, s32 showLeadingZeros, s32 glyphBankSelector, s32 paletteOverride, s32 priority, s32 useOverflowGlyphs);
extern s32 SaveData_GetByteVariable(s32 variableId);
extern u32 ItemAbility_BuildLearningRows(s32 unit, u32 itemId, s32 clearRowCount, void *learningRowsOut);
extern u32 ItemInfo_GetAbilityIconIndex(u32 abilityId);
extern void MenuGraphics_DrawSubSpriteRange(void *spriteList, s32 firstSpriteIndex, s32 lastSpriteIndex, s32 xTranslation, s32 yTranslation, s32 priority, s32 f, s32 paletteOverride);
extern void ItemInfo_UploadJobLabel(u32 labelSlotIndex, u32 jobLabelId);
extern s32 AbilityProgress_GetDisplayValue(u32 progressValue);
extern void MenuGraphics_DrawSubSprites(s32 startOamIndex, void *spriteList, s32 xTranslation, s32 yTranslation, s32 priority, s32 e, s32 paletteOverride, s32 g);
extern void MenuText_UpdateCachedMessage(void *textObjectId, u32 messageId, s32 xPosition, s32 yPosition, s32 bgIndex, void *cachedMessageId, s32 fontPaletteEntryIndex);
extern void MenuText_ClearCachedMessage(void *textObjectId, void *cachedMessageId);
extern void MenuGraphics_QueueSubOam(void);

#define C(o) gItemInfoViewLayoutPrefix.h[(o) / 2]

void ItemInfo_DrawItemStats(void)
{
    ItemAbilityLearningRowAccess learningRows[3];
    u8 *itemRecord = 0;
    s32 statValue;
    u32 itemIdValid;
    s32 learningRowIndex;
    u16 *cachedMessageIds;
    ItemAbilityLearningRowAccess *learningRow;
    u32 abilityIconIndex;
    u32 learningRowCount;
    if (gItemInfoState.itemId == 0) goto z;
    if (gItemInfoState.itemId < 0x19c) {
        itemIdValid = 1;
        goto t;
    }
z:
    itemIdValid = 0;
t:
    if (itemIdValid != 0) {
        itemRecord = ItemData_GetRecord(gItemInfoState.itemId);
    }
    SubOam_ClearRange(0, -1);
    if (itemRecord != 0 && gItemInfoState.itemId != 0) {
        if (itemRecord[0x19] != 0) {
            ItemInfo_DrawNumber(0, itemRecord[0x19], 3, (s16)(C(0x2a) + C(0x2c)), C(0x2e), C(0xa), 0, 1, -1, 0, 0);
        }
        if (itemRecord[0x1a] != 0) {
            ItemInfo_DrawNumber(0, itemRecord[0x1a], 3, (s16)(C(0x2a) + C(0x2c)), C(0x30), C(0xa), 0, 1, -1, 0, 0);
        }
        if (itemRecord[0x18] != 0) {
            ItemInfo_DrawNumber(0, itemRecord[0x18], 3, (s16)(C(0x2a) + C(0x2c)), C(0x32), C(0xa), 0, 1, -1, 0, 0);
        }
        if (itemRecord[0x17] != 0) {
            ItemInfo_DrawNumber(0, itemRecord[0x17], 3, (s16)(C(0x2a) + C(0x2c)), C(0x34), C(0xa), 0, 1, -1, 0, 0);
        }
        statValue = itemRecord[0x13];
        if (gItemInfoState.itemId == 0x3f) {
            statValue = (s16)(statValue + SaveData_GetByteVariable(5));
        }
        if (statValue > 0) {
            ItemInfo_DrawNumber(0, statValue, 3, (s16)(C(0x2a) + C(0x2c)), C(0x36), C(0xa), 0, 1, -1, 0, 0);
        }
        statValue = itemRecord[0x14];
        if (gItemInfoState.itemId == 0x152) {
            statValue = (s16)(statValue + SaveData_GetByteVariable(6));
        }
        if (statValue > 0) {
            ItemInfo_DrawNumber(0, statValue, 3, (s16)(C(0x2a) + C(0x2c)), C(0x38), C(0xa), 0, 1, -1, 0, 0);
        }
        if (itemRecord[0x15] != 0) {
            ItemInfo_DrawNumber(0, itemRecord[0x15], 3, (s16)(C(0x2a) + C(0x2c)), C(0x3a), C(0xa), 0, 1, -1, 0, 0);
        }
        if (itemRecord[0x16] != 0) {
            ItemInfo_DrawNumber(0, itemRecord[0x16], 3, (s16)(C(0x2a) + C(0x2c)), C(0x3c), C(0xa), 0, 1, -1, 0, 0);
        }
    }
    learningRowCount = ItemAbility_BuildLearningRows(0, gItemInfoState.itemId, 3, learningRows);
    cachedMessageIds = gItemInfoDetailCachedMessageIds;
    learningRowIndex = 0;
    goto cond1;
body1:
    {
        learningRow = &learningRows[learningRowIndex];
        abilityIconIndex = ItemInfo_GetAbilityIconIndex(learningRow->abilityId);
        if (learningRow->progressDisplaySuppressed == 0) {
            MenuGraphics_DrawSubSpriteRange(gItemInfoSpriteLoad.spriteLists + (learningRowIndex + 0x37), 3, -1, 0x80, 0x60, 2, 0, -1);
            ItemInfo_UploadJobLabel((u8)learningRowIndex, learningRow->jobLabelId);
            ItemInfo_DrawNumber(0, (s16)AbilityProgress_GetDisplayValue(learningRow->learningLimit), 3, C(0xa8), gItemInfoItemProgressYsAndAbilityIconX[learningRowIndex], C(0xc), 0, 0, -1, 2, 0);
        }
        MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.spriteLists + (abilityIconIndex + 0x19), C(0xb0), gItemInfoItemAbilityIconYPositions[learningRowIndex], 2, 0, -1, 0);
    }
    learningRowIndex++;
cond1:
    if (learningRowIndex < (s32)learningRowCount) goto body1;
    learningRowIndex = 0;
    goto cond2;
body2:
    {
        learningRow = &learningRows[learningRowIndex];
        if (learningRowIndex < (s32)learningRowCount) {
            MenuText_UpdateCachedMessage(&gItemInfoDetailTextHandles[learningRowIndex + 1], (u16)(learningRow->abilityId + 0xbb8), C(0xa0), gItemInfoItemLearningTextYsAndProgressX[learningRowIndex], 1, cachedMessageIds + (learningRowIndex + 1), 0);
        } else {
            MenuText_ClearCachedMessage(&gItemInfoDetailTextHandles[learningRowIndex + 1], cachedMessageIds + (learningRowIndex + 1));
        }
    }
    learningRowIndex++;
cond2:
    if (learningRowIndex < 3) goto body2;
    MenuGraphics_QueueSubOam();
}
