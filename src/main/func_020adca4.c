#include "types.h"
extern struct { u8 pad[0x6d6]; u8 f6d6; u8 pad2[0x76c - 0x6d7]; u8 f76c; } data_02130510;
extern u32 data_02130c04[];
extern struct { u8 b0 : 1; } data_02130c64[];
void func_020adca4(u32 a, s32 b) {
    s32 i;
    u8 n;
    if (data_02130510.f6d6 == 0) return;
    i = 0;
    n = data_02130510.f76c;
    goto cond;
body:
    if (data_02130c04[i] == a) {
        if (b == 0) {
            data_02130c64[i].b0 = 0;
        } else {
            data_02130c64[i].b0 = 1;
        }
        return;
    }
    i++;
cond:
    if (i < n) goto body;
}
