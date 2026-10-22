#pragma opt_strength_reduction off
#include "types.h"

typedef struct { u32 pad[2]; u32 pad2 : 22; u32 f : 1; } B;

extern B *func_020b1888(void *p, u32 i);
extern void func_020b0b90(B *b);
extern u8 data_ov007_0214235b[];
extern u8 data_ov007_02142304[];

void func_ov007_021370c0(u8 *p, u32 idx)
{
    u8 *q = p;
    u8 *row; u8 *tbl; s32 i;
    i = 0; tbl = data_ov007_02142304; row = data_ov007_0214235b + idx * 4;
    goto cond;
body: {
        B *b = func_020b1888(q + 0x24, tbl[i]);
        switch (i[row]) {
        case 0xfe:
            b->f = 1;
            break;
        case 0xff:
            b->f = 0;
            break;
        default:
            func_020b0b90(b);
            break;
        }
        i++;
    }
cond:
    if (i < 4) goto body;
}
