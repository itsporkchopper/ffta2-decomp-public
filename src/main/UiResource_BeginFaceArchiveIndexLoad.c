#include "types.h"
extern char gFaceRomIndexPath[];
extern struct { u32 pad[3]; u32 f; } data_0212f27c;
extern u32 UiResource_LoadFileByMode(char *a, u32 b, u32 c);
void UiResource_BeginFaceArchiveIndexLoad(void)
{
    data_0212f27c.f = UiResource_LoadFileByMode(gFaceRomIndexPath, 0, 1);
}
