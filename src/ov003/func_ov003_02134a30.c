#include "types.h"

typedef struct { u8 pad[3]; u8 a; u8 b; u8 pad2[3]; } E8;
extern u8 *data_ov003_0213f0a0;
extern u8 *func_02083348(void);
extern u32 func_020d0c50(u32 a);
extern u32 func_0201eb88(u32 a);

void func_ov003_02134a30(void)
{
    E8 *e;
    u8 *p = func_02083348();
    if (p[0x40] != p[0x41]) {
        p[0x41] = p[0x40];
        e = *(E8 **)(data_ov003_0213f0a0 + 0x13c) + func_020d0c50(0x16);
        if (e->a != 0 && func_0201eb88(0) % 101 <= e->a) {
            *(u32 *)(data_ov003_0213f0a0 + 0x8398) = e->b;
        } else {
            *(u32 *)(data_ov003_0213f0a0 + 0x8398) = 0;
        }
        p[0x42] = *(u32 *)(data_ov003_0213f0a0 + 0x8398);
    } else {
        *(u32 *)(data_ov003_0213f0a0 + 0x8398) = p[0x42];
    }
}
