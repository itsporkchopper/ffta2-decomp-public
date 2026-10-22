#include "types.h"

typedef struct { u32 fn; u32 flag; u32 arg; } Ent;
extern Ent data_0211e93c[];
extern u32 data_027e0000[];

void func_020065f4(u32 mask, u32 val)
{
    s32 i;
    for (i = 0; i < 0x16; i++) {
        if (mask & 1) {
            Ent *e = 0;
            if (i >= 8 && i <= 11) {
                e = &data_0211e93c[i - 8];
            } else if (i >= 3 && i <= 6) {
                e = &data_0211e93c[i + 1];
            } else {
                data_027e0000[i] = val;
            }
            if (e != 0) {
                e->fn = val;
                e->arg = 0;
                e->flag = 1;
            }
        }
        mask >>= 1;
    }
}
