#include "types.h"
typedef struct { u16 messageIdOverride; u8 textAlignmentMode; u8 pad[5]; } UnitWindowSelectionDescriptorView;
extern void Battle_SetUnitWindowSelection(s32 unit, s32 requestUnitSelection, s32 windowIndex, void *selectionDescriptor);
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern s32 Unit_GetProperty(s32 unit, s32 propertyId);
void Battle_SetUnitWindowSelectionFromUnit(s32 unit, s32 requestUnitSelection)
{
    UnitWindowSelectionDescriptorView windowSelectionDescriptor;
    if (unit == 0) {
        Battle_SetUnitWindowSelection(unit, requestUnitSelection, 0, 0);
        return;
    }
    MI_CpuFill8(&windowSelectionDescriptor, 0, 8);
    windowSelectionDescriptor.textAlignmentMode = 2;
    windowSelectionDescriptor.messageIdOverride = Unit_GetProperty(unit, 9);
    Battle_SetUnitWindowSelection(unit, requestUnitSelection, 0, &windowSelectionDescriptor);
}
