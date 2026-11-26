#include "types.h"

typedef struct {
    u8 f[5];
} E;
extern E data_ov007_021423ab[];

u32 MenuWidget_GetCompositePageCount(u32 i)
{
    if (i >= 10) {
        return 0;
    }
    return data_ov007_021423ab[i].f[0];
}
