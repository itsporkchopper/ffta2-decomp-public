#include "types.h"

typedef struct {
    u8 f[10];
} E;
extern E data_ov007_021428e5[];

u32 func_ov007_02136180(u32 i)
{
    if (i >= 6) {
        return 0;
    }
    return data_ov007_021428e5[i].f[0];
}
