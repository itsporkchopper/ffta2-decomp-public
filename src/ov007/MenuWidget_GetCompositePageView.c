#include "types.h"

typedef struct {
    u8 f[5];
} E;
extern E data_ov007_021423ac[];
extern u32 func_ov007_021362b4(u32 i);

u32 MenuWidget_GetCompositePageView(u32 i, u32 j)
{
    if (j >= func_ov007_021362b4(i)) {
        return 5;
    }
    return data_ov007_021423ac[i].f[j];
}
