#include "types.h"
typedef struct { u8 p[0x76c]; u8 n; } G;
extern G data_02130510;
extern void *data_02130c04[];
typedef struct { u8 f : 1; } F;
extern F data_02130c64[];
#pragma opt_common_subs off
#pragma opt_loop_invariants off
s32 MenuGraphics_IsUnitStripEntryFlagSet(void *key)
{
    s32 i = 0;
    goto cond;
body:
    if (data_02130c04[i] == key) return data_02130c64[i].f == 1;
    i++;
cond:
    if (i < data_02130510.n) goto body;
    return 0;
}
