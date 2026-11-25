#include "types.h"
extern u8 data_027e0058;
u8 Graphics_AdvancePolygonId(void)
{
    data_027e0058++;
    if (data_027e0058 == 0x40) {
        data_027e0058 = 0x21;
    }
    return data_027e0058;
}
