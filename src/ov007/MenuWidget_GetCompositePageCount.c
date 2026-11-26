#include "types.h"

typedef struct {
    u8 f[5];
} E;
extern E gMenuWidgetCompositePageCountBase[];

u32 MenuWidget_GetCompositePageCount(u32 i)
{
    if (i >= 10) {
        return 0;
    }
    return gMenuWidgetCompositePageCountBase[i].f[0];
}
