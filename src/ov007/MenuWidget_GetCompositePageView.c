#include "types.h"

typedef struct {
    u8 f[5];
} MenuWidgetCompositePageStrideAccess;
extern MenuWidgetCompositePageStrideAccess gMenuWidgetCompositePageRecordSuffixStorage[];
extern u32 MenuWidget_GetCompositePageCount(u32 i);

u32 MenuWidget_GetCompositePageView(u32 tableIndex, u32 pageIndex)
{
    if (pageIndex >= MenuWidget_GetCompositePageCount(tableIndex)) {
        return 5;
    }
    return gMenuWidgetCompositePageRecordSuffixStorage[tableIndex].f[pageIndex];
}
