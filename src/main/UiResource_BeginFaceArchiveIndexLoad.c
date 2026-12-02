#include "types.h"
extern char gFaceRomIndexPath[];
extern struct { u32 pad[3]; u32 f; } gUiMenuColorCount;
extern u32 UiResource_LoadFileByMode(char *path, u32 heapId, u32 mode);
void UiResource_BeginFaceArchiveIndexLoad(void)
{
    gUiMenuColorCount.f = UiResource_LoadFileByMode(gFaceRomIndexPath, 0, 1);
}
