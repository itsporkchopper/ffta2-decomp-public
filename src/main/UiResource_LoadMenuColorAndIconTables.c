#include "types.h"
typedef struct { u16 f0; u16 pad; void *f4; void *f8; void *fc; void *f10; void *f14; void *f18; void *f1c; } G;
extern G gUiMenuColorCount;
extern char gMenuColorPath[], gItemIconBhd00Path[], gItemIconBhd01Path[], gItemIconBhd02Path[];
extern void *UiResource_LoadFileByMode(char *a, u32 b, u32 c);
extern u32 Mem_GetAllocationSize(void *p);
void UiResource_LoadMenuColorAndIconTables(void)
{
    if (gUiMenuColorCount.f8 != 0) return;
    gUiMenuColorCount.f8 = UiResource_LoadFileByMode(gMenuColorPath, 0, 1);
    gUiMenuColorCount.f14 = UiResource_LoadFileByMode(gItemIconBhd00Path, 0, 1);
    gUiMenuColorCount.f18 = UiResource_LoadFileByMode(gItemIconBhd01Path, 0, 1);
    gUiMenuColorCount.f1c = UiResource_LoadFileByMode(gItemIconBhd02Path, 0, 1);
    gUiMenuColorCount.f0 = Mem_GetAllocationSize(gUiMenuColorCount.f8) >> 1;
}
