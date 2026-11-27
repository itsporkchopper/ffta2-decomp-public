#include "types.h"
extern struct { u8 *p; u8 *q; } data_02131b7c;
extern s32 MenuWidget_FindPackedChoiceTypeByKey(u8 *, u32);
void MenuWidget_SetHostListViewByChoiceKey(u32 a, u32 b)
{
    s32 r;
    if (data_02131b7c.p == 0) return;
    if (a >= 6 || b >= 7) return;
    r = MenuWidget_FindPackedChoiceTypeByKey(data_02131b7c.p + 0x88, a);
    if (r == 5) return;
    (data_02131b7c.q + r)[6] = b;
}
