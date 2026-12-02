#include "types.h"

// linker-alias: gBattleFirstUnitWindowSelectedSlotIndex gBattleFirstUnitWindowSelectionDescriptor 8 .bss
// linker-alias: gBattleFirstUnitWindowSelectionDescriptorReservedBytes gBattleFirstUnitWindowSelectionDescriptor 9 .bss
// linker-alias: gBattleFirstUnitWindowSelectionFlags gBattleFirstUnitWindowSelectionDescriptor 12 .bss
// linker-alias: gBattleSecondUnitWindowSelectionDescriptor gBattleFirstUnitWindowSelectionDescriptor 16 .bss
// linker-alias: gBattleSecondUnitWindowSelectedSlotIndex gBattleFirstUnitWindowSelectionDescriptor 24 .bss
// linker-alias: gBattleSecondUnitWindowSelectionDescriptorReservedBytes gBattleFirstUnitWindowSelectionDescriptor 25 .bss
// linker-alias: gBattleSecondUnitWindowSelectionFlags gBattleFirstUnitWindowSelectionDescriptor 28 .bss
typedef struct {
    u16 messageIdOverride;
    u16 secondDescriptorHalfword;
    u32 descriptorWord;
    u8 selectedSlotIndex;
    u8 reserved[3];
    u32 selectionFlags;
} BattleUnitWindowSelectionDescriptor;

typedef struct {
    u8 selectedSlotIndex;
    u8 followingBytes[15];
} BattleUnitWindowSlotIndexView;

typedef struct {
    u32 selectionFlags;
    u8 followingBytes[12];
} BattleUnitWindowFlagsView;

BattleUnitWindowSelectionDescriptor gBattleFirstUnitWindowSelectionDescriptor[2];
extern BattleUnitWindowSlotIndexView gBattleFirstUnitWindowSelectedSlotIndex[];
extern BattleUnitWindowFlagsView gBattleFirstUnitWindowSelectionFlags[];
extern u8 gBattlePendingUnitWindowSelectionStorage;

extern void MI_CpuFill8(void *p, s32 v, s32 n);
void Battle_ResetUnitWindowState(void)
{
    gBattlePendingUnitWindowSelectionStorage = 0;
    MI_CpuFill8(gBattleFirstUnitWindowSelectionDescriptor, 0, sizeof(gBattleFirstUnitWindowSelectionDescriptor));
}

extern void MI_CpuCopy8(void *source, void *destination, s32 n);
void Battle_CopyUnitWindowSelectionDescriptor(void *descriptorOut, s32 windowIndex)
{
    MI_CpuCopy8(&gBattleFirstUnitWindowSelectionDescriptor[windowIndex], descriptorOut, 8);
}

extern s32 Battle_GetUnitBySlotIndex(s32 slotNumber);
s32 Battle_GetUnitWindowSelectedUnit(s32 windowIndex)
{
    u8 selectedSlotIndex = gBattleFirstUnitWindowSelectedSlotIndex[windowIndex].selectedSlotIndex;
    if (selectedSlotIndex == 0) {
        return 0;
    }
    return Battle_GetUnitBySlotIndex(selectedSlotIndex);
}

#pragma push
extern s32 UiWindow_TryShowUnitMessageWindow(s32 sharedWindowId, s32 unitAddress, void *options);
extern s32 MenuGraphics_RequestUnitSelection(s32 requestedUnit);
#pragma opt_strength_reduction off
void Battle_ApplyPendingUnitWindowSelections(void)
{
    s32 windowIndex = 0;
    u8 pendingSlotIndex;
    goto cond;
body:
    if (gBattleFirstUnitWindowSelectionFlags[windowIndex].selectionFlags & 1) {
        if (UiWindow_TryShowUnitMessageWindow(windowIndex, Battle_GetUnitBySlotIndex(gBattleFirstUnitWindowSelectedSlotIndex[windowIndex].selectedSlotIndex), &gBattleFirstUnitWindowSelectionDescriptor[windowIndex]) != 0) {
            gBattleFirstUnitWindowSelectionFlags[windowIndex].selectionFlags &= ~1;
        }
    }
    windowIndex++;
cond:
    if (windowIndex < 2) goto body;
    pendingSlotIndex = gBattlePendingUnitWindowSelectionStorage;
    if (pendingSlotIndex != 0) {
        if (MenuGraphics_RequestUnitSelection(Battle_GetUnitBySlotIndex(pendingSlotIndex)) != 0) {
            gBattlePendingUnitWindowSelectionStorage = 0;
        }
    }
}
#pragma pop

typedef struct { u32 a; u32 b; } P8;
extern s32 MenuGraphics_GetSelectedUnit(void);
extern s32 Unit_GetProperty(s32 unit, s32 propertyId);
extern void UiWindow_HideSharedMessageWindow(s32 a);
extern void Battle_ApplyPendingUnitWindowSelections(void);

static inline BOOL chk(s32 unit)
{
    return (Unit_GetProperty(unit, 8) & 0x20) != 0;
}

void Battle_SetUnitWindowSelection(s32 unit, s32 requestUnitSelection, s32 windowIndex, u16 *selectionDescriptor)
{
    BattleUnitWindowSelectionDescriptor *windowSelection = &gBattleFirstUnitWindowSelectionDescriptor[windowIndex];
    u8 selectedSlotIndex;
    u32 messageIdOverride;
    if (requestUnitSelection != 0 && unit != 0) {
        s32 menuSelectedUnit = MenuGraphics_GetSelectedUnit();
        if (menuSelectedUnit != unit) {
            gBattlePendingUnitWindowSelectionStorage = Unit_GetProperty(unit, 2);
        }
    }
    if (unit == 0 || chk(unit)) {
        gBattlePendingUnitWindowSelectionStorage = 0;
        MI_CpuFill8(windowSelection, 0, 0x10);
        UiWindow_HideSharedMessageWindow(windowIndex);
        return;
    }
    selectedSlotIndex = Unit_GetProperty(unit, 2);
    if (selectedSlotIndex == windowSelection->selectedSlotIndex) {
        messageIdOverride = selectionDescriptor == 0 ? 0 : *selectionDescriptor;
        if (windowSelection->messageIdOverride == messageIdOverride) {
            Battle_ApplyPendingUnitWindowSelections();
            return;
        }
    }
    windowSelection->selectedSlotIndex = selectedSlotIndex;
    windowSelection->selectionFlags |= 1;
    if (selectionDescriptor != 0) {
        *(P8 *)windowSelection = *(P8 *)selectionDescriptor;
    } else {
        MI_CpuFill8(windowSelection, 0, 8);
    }
    Battle_ApplyPendingUnitWindowSelections();
}
