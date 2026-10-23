#include "types.h"
#pragma opt_propagation off
typedef struct { u16 v; u8 pad[14]; } E;
extern u8 data_02119bd6[];
extern u8 data_02119bd7[];
extern E data_02119bd4[];
extern s32 func_020d0bf8(u32 v);
s32 func_020459b0(u8 *out, s32 i) {
    u8 x = data_02119bd6[i * 16];
    u8 y = data_02119bd7[i * 16];
    out[0] = x;
    out[1] = y;
    return func_020d0bf8(data_02119bd4[i].v);
}
