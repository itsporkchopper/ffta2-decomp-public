#include "types.h"
typedef struct { u8 pad0[0x10]; u8 f10[0x1df]; u8 f1ef; u8 pad[2]; u16 b : 9; u16 c : 1; } G;
extern G *data_021289dc;
extern struct { u8 pad[0x1e8]; s32 n; } data_0212876c;
extern s32 data_02128854[];
s32 func_02029e7c(s32 i)
{
    if (data_021289dc->c == 0) {
        if (i > data_021289dc->f1ef) return -1;
        return data_021289dc->f10[i];
    }
    if (i == -1) i = 0;
    if (i >= data_0212876c.n) return -1;
    return data_02128854[i];
}
