#include "types.h"

typedef struct {
    u8 pad[0xc];
    u32 fc;
} G;

extern G data_ov008_02139b40;

u32 func_ov008_02138cb0(void)
{
    return data_ov008_02139b40.fc;
}
