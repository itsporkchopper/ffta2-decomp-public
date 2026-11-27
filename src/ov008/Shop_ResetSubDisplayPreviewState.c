#include "types.h"

typedef struct { u8 pad[0x12]; s8 a; u8 pad2[0x39]; u8 b; } G;
extern G gShopRecipePreviewSelection;
extern s32 gShopPreviewGroupLabelObjectIds[];
extern void MI_CpuFill8(void *p, u32 v, u32 n);

void Shop_ResetSubDisplayPreviewState(void)
{
    s32 i;
    MI_CpuFill8(&gShopRecipePreviewSelection, 0, 0x50);
    i = 0;
    goto cond;
body:
    gShopPreviewGroupLabelObjectIds[i] = -1;
    i++;
cond:
    if (i < 7) goto body;
    gShopRecipePreviewSelection.a = -1;
    gShopRecipePreviewSelection.b = 11;
}
