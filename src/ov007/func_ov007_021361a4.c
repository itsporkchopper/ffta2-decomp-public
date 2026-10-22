#include "types.h"

typedef struct {
    u8 f[10];
} E;
extern E data_ov007_021428e6[];
extern u32 func_ov007_02136180(u32 i);

u32 func_ov007_021361a4(u32 i, u32 j)
{
    if (j >= func_ov007_02136180(i)) {
        return 0xb;
    }
    return data_ov007_021428e6[i].f[j];
}
