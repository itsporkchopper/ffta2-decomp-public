#include "types.h"

typedef struct {
    u8 f[5];
} MenuWidgetCompositePageStrideAccess;
extern MenuWidgetCompositePageStrideAccess data_ov007_021423ac[];
extern u32 func_ov007_021362b4(u32 i);

u32 MenuWidget_GetCompositePageView(u32 tableIndex, u32 pageIndex)
{
    if (pageIndex >= func_ov007_021362b4(tableIndex)) {
        return 5;
    }
    return data_ov007_021423ac[tableIndex].f[pageIndex];
}
