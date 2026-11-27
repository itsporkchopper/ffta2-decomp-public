#include "types.h"

extern s32 MenuWidget_FindEntryGridCellIndex(void *s, u32 id);
extern void MenuWidget_SetIconGridSelectionIndex(void *o, s32 i);
extern u32 MenuWidget_SelectGridCell(void *s, s32 i, u32 f);

u32 MenuWidget_SelectGridEntryById(u8 *s, u32 id)
{
    s32 i = MenuWidget_FindEntryGridCellIndex(s, id);
    if (i == -1) return 0;
    MenuWidget_SetIconGridSelectionIndex(*(void **)(s + 0x720), i);
    return MenuWidget_SelectGridCell(s, i, 1);
}
