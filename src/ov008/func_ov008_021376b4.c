#include "types.h"

extern u16 data_ov008_02139b60[];

u32 func_ov008_021376b4(u32 i)
{
    if (i >= 3) {
        return 0;
    }
    return data_ov008_02139b60[i];
}
