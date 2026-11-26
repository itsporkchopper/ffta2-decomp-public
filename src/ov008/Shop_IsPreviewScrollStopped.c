#include "types.h"

typedef struct {
    u8 pad[0x4a];
    s16 f4a;
} S;

extern S data_ov008_02139b60;

u32 Shop_IsPreviewScrollStopped(void)
{
    return data_ov008_02139b60.f4a == 0;
}
