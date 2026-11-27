#include "types.h"
typedef struct { u16 f0; u16 pad; void *f4; void *f8; void *fc; void *f10; void *f14; void *f18; void *f1c; } G;
extern G data_0212f27c;
extern char gMenuColorPath[], gItemIconBhd00Path[], gItemIconBhd01Path[], gItemIconBhd02Path[];
extern void *UiResource_LoadFileByMode(char *a, u32 b, u32 c);
extern u32 Mem_GetAllocationSize(void *p);
void UiResource_LoadMenuColorAndIconTables(void)
{
    if (data_0212f27c.f8 != 0) return;
    data_0212f27c.f8 = UiResource_LoadFileByMode(gMenuColorPath, 0, 1);
    data_0212f27c.f14 = UiResource_LoadFileByMode(gItemIconBhd00Path, 0, 1);
    data_0212f27c.f18 = UiResource_LoadFileByMode(gItemIconBhd01Path, 0, 1);
    data_0212f27c.f1c = UiResource_LoadFileByMode(gItemIconBhd02Path, 0, 1);
    data_0212f27c.f0 = Mem_GetAllocationSize(data_0212f27c.f8) >> 1;
}
