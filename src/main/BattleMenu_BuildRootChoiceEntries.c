#include "types.h"
extern s32 gBattleMenuCurrentTextRequestEnabled;
extern struct { u16 rememberedChoiceValue; u16 p; } gBattleMenuFirstRememberedChoiceValue[];
extern struct { u8 rememberedChoiceDisplayRow; u8 p[3]; } gBattleMenuFirstRememberedChoiceDisplayRow[];
extern u32 Msg_GetString(u32 messageId, s32 stringAddressOut, s32 c);
extern void Unit_GetTilePosition(u32 unit, u8 *tileXOut, u8 *tileYOut);
extern s32 SaveData_GetTileFlagsAtPosition(u32 tileX, u32 tileY);
extern s32 SaveData_GetTileFlagGridPrefixByte(s32 prefixIndex);
extern s32 Unit_CanResetMappedTypeAtCurrentTile(u32 unit);
extern s32 Unit_IsType34WithAllowedAdjacentTypeRange5CTo61Target(u32 unit);
extern s32 Unit_TestFlagSafe(u32 unit, s32 flagIndex);
extern s32 SaveData_GetFlag(s32 saveFlagId);
extern s32 BitArray_Test(u8 *bitArray, s32 bitIndex);
extern void BitArray_Set(u8 *bitArray, s32 bitIndex, s32 bitValue);
extern void BattleMenu_DisableEntry(void *choiceHost, s32 choiceIndex);
typedef struct {
    u8 pad0[0x7c];
    u32 unit;
    u32 battleSlot;
    u8 pad1[0x5ac - 0x84];
    u32 choiceControlFlags;
    u8 pad2[0x7e0 - 0x5b0];
    u32 lo : 8;
    u32 choiceTypeIndex : 7;
    u32 x15 : 1;
    u32 tileChoiceCode : 4;
    u32 x20 : 9;
    u32 tilePrefixChoiceMode : 1;
} BattleRootChoiceHostAccessView;
typedef struct {
    u32 configuredListLayoutMode;
    u8 pad4[0x1a - 4];
    u8 configuredVisibleRowCount;
    u8 pad1b[0x20 - 0x1b];
    u32 primaryTitleSelector;
} BattleRootChoiceListConfigPrefixView;
static inline s32 either(u32 unit, s32 firstFlagIndex, s32 secondFlagIndex)
{
    if (Unit_TestFlagSafe(unit, firstFlagIndex) != 0 || Unit_TestFlagSafe(unit, secondFlagIndex) != 0) return 1;
    return 0;
}
s32 BattleMenu_BuildRootChoiceEntries(BattleRootChoiceHostAccessView *choiceHost, BattleRootChoiceListConfigPrefixView *listConfiguration, u8 *choiceListData)
{
    s32 m;
    s32 choiceIndex;
    u8 tileChoiceCode;
    u8 tileX = 0;
    u32 unitForFlagTests;
    u8 tileY = 0;
    s32 optionalTileChoiceCount = 0;
    s32 hasTileChoice = 0;
    gBattleMenuCurrentTextRequestEnabled = 0;
    if (choiceHost->battleSlot != 0) {
        s32 tilePrefixIndex;
        s32 tilePrefixMessageOffset;
        Unit_GetTilePosition(choiceHost->unit, &tileX, &tileY);
        tileChoiceCode = (SaveData_GetTileFlagsAtPosition(tileX, tileY) >> 3) & 0xf;
        if (Unit_CanResetMappedTypeAtCurrentTile(choiceHost->unit) != 0) {
            tileChoiceCode = 0xd;
        } else if (Unit_IsType34WithAllowedAdjacentTypeRange5CTo61Target(choiceHost->unit) != 0) {
            tileChoiceCode = 0xe;
        }
        if (tileChoiceCode != 0) {
            choiceHost->tileChoiceCode = tileChoiceCode;
            *(u32 *)(choiceListData + 4) = Msg_GetString((u16)(tileChoiceCode + 0x4d + 0x2300), 0, 0);
            *(u16 *)(choiceListData + 0x408) = 1;
            hasTileChoice = 1;
        } else {
            tilePrefixIndex = (u8)(SaveData_GetTileFlagsAtPosition(tileX, tileY) & 7);
            if (tilePrefixIndex != 0) {
                choiceHost->tileChoiceCode = tilePrefixIndex;
                tilePrefixMessageOffset = SaveData_GetTileFlagGridPrefixByte(tilePrefixIndex);
                choiceHost->tilePrefixChoiceMode = 1;
                *(u32 *)(choiceListData + 4) = Msg_GetString((u16)(tilePrefixMessageOffset + 0x35c + 0x2000), 0, 0);
                *(u16 *)(choiceListData + 0x408) = 1;
                hasTileChoice = 1;
            }
        }
        if (hasTileChoice != 0) {
            if (Unit_TestFlagSafe(choiceHost->unit, 0xb) != 0 || Unit_TestFlagSafe(choiceHost->unit, 0x20) != 0 || Unit_TestFlagSafe(choiceHost->unit, 0xe) != 0) BattleMenu_DisableEntry(choiceHost, 0);
            if ((choiceHost->choiceControlFlags & 1) == 0) BitArray_Set((u8 *)choiceHost + 0x3c4 + 0x400, 0, 1);
            optionalTileChoiceCount++;
        }
    }
    *(u32 *)(choiceListData + optionalTileChoiceCount * 4 + 4) = Msg_GetString(0x2335, 0, 0);
    *(u16 *)(choiceListData + optionalTileChoiceCount * 2 + 0x408) = 2;
    if ((choiceHost->choiceControlFlags & 2) == 0) BitArray_Set((u8 *)choiceHost + 0x3c4 + 0x400, optionalTileChoiceCount, 1);
    unitForFlagTests = choiceHost->unit;
    if (either(unitForFlagTests, 0x1f, 0x46) != 0) BattleMenu_DisableEntry(choiceHost, optionalTileChoiceCount);
    *(u32 *)(choiceListData + (optionalTileChoiceCount + 1) * 4 + 4) = Msg_GetString(0x2336, 0, 0);
    *(u16 *)(choiceListData + (optionalTileChoiceCount + 1) * 2 + 0x408) = 3;
    if ((choiceHost->choiceControlFlags & 1) == 0) BitArray_Set((u8 *)choiceHost + 0x3c4 + 0x400, optionalTileChoiceCount + 1, 1);
    if (SaveData_GetFlag(0x32) != 0) BitArray_Set((u8 *)choiceHost + 0x3c4 + 0x400, optionalTileChoiceCount + 1, 1);
    if (Unit_TestFlagSafe(choiceHost->unit, 0xb) != 0 || Unit_TestFlagSafe(choiceHost->unit, 0x20) != 0) BattleMenu_DisableEntry(choiceHost, optionalTileChoiceCount + 1);
    *(u32 *)(choiceListData + (optionalTileChoiceCount + 2) * 4 + 4) = Msg_GetString(0x2337, 0, 0);
    *(u16 *)(choiceListData + (optionalTileChoiceCount + 2) * 2 + 0x408) = 4;
    if (SaveData_GetFlag(0x33) != 0) BitArray_Set((u8 *)choiceHost + 0x3c4 + 0x400, optionalTileChoiceCount + 2, 1);
    if (SaveData_GetFlag(0x32) != 0 && (choiceHost->choiceControlFlags & 2) != 0) BitArray_Set((u8 *)choiceHost + 0x3c4 + 0x400, optionalTileChoiceCount + 2, 1);
    listConfiguration->configuredListLayoutMode = (optionalTileChoiceCount + 3) == 4;
    listConfiguration->primaryTitleSelector = 2;
    listConfiguration->configuredVisibleRowCount = optionalTileChoiceCount + 3;
    if (gBattleMenuFirstRememberedChoiceValue[choiceHost->choiceTypeIndex].rememberedChoiceValue == 0) {
        gBattleMenuFirstRememberedChoiceValue[choiceHost->choiceTypeIndex].rememberedChoiceValue = 2;
        gBattleMenuFirstRememberedChoiceDisplayRow[choiceHost->choiceTypeIndex].rememberedChoiceDisplayRow = 0;
    }
    choiceIndex = 0;
    goto cond;
body:
    if (optionalTileChoiceCount + 3 == 4 && choiceIndex == 0) goto next;
    if (BitArray_Test((u8 *)choiceHost + 0x3c4 + 0x400, choiceIndex) != 0) goto next;
    gBattleMenuFirstRememberedChoiceValue[choiceHost->choiceTypeIndex].rememberedChoiceValue = *(u16 *)(choiceListData + choiceIndex * 2 + 0x408);
    gBattleMenuFirstRememberedChoiceDisplayRow[choiceHost->choiceTypeIndex].rememberedChoiceDisplayRow = 0;
    goto done;
next:
    choiceIndex++;
cond:
    if (choiceIndex < optionalTileChoiceCount + 3) goto body;
done:
    return optionalTileChoiceCount + 3;
}
