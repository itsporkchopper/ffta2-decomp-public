#include "types.h"
typedef struct { u8 a; u8 pad[9]; } E;
extern E gMenuWidgetListPresetVisibleRowCountBase[];
u8 MenuWidget_GetListPresetVisibleRowCount(u32 i)
{
    if (i >= 6) return 0;
    return gMenuWidgetListPresetVisibleRowCountBase[i].a;
}
