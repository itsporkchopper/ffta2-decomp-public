#include "types.h"
typedef struct { u16 menuColorCount; u16 pad; void *f4; void *menuColorTable; void *fc; void *f10; void *itemIconBhd00Table; void *itemIconBhd01Table; void *itemIconBhd02Table; } UiMenuColorTables;
extern UiMenuColorTables gUiMenuColorCount;
extern char gMenuColorPath[], gItemIconBhd00Path[], gItemIconBhd01Path[], gItemIconBhd02Path[];
extern void *UiResource_LoadFileByMode(char *path, u32 heapId, u32 mode);
extern u32 Mem_GetAllocationSize(void *p);
void UiResource_LoadMenuColorAndIconTables(void)
{
    if (gUiMenuColorCount.menuColorTable != 0) return;
    gUiMenuColorCount.menuColorTable = UiResource_LoadFileByMode(gMenuColorPath, 0, 1);
    gUiMenuColorCount.itemIconBhd00Table = UiResource_LoadFileByMode(gItemIconBhd00Path, 0, 1);
    gUiMenuColorCount.itemIconBhd01Table = UiResource_LoadFileByMode(gItemIconBhd01Path, 0, 1);
    gUiMenuColorCount.itemIconBhd02Table = UiResource_LoadFileByMode(gItemIconBhd02Path, 0, 1);
    gUiMenuColorCount.menuColorCount = Mem_GetAllocationSize(gUiMenuColorCount.menuColorTable) >> 1;
}
