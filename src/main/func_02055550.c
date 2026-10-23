#include "types.h"
extern const u8 data_0211c3f8[], data_0211c404[], data_0211c410[];
extern void *func_020a370c(const u8 *);
extern void *func_020a38e8(void *, s32);

void *func_02055550(void **o, s32 k)
{
    void *t = 0;
    switch (k) {
    case 0:
        t = func_020a370c(data_0211c3f8);
        o[0] = func_020a38e8(t, 0);
        o[1] = func_020a38e8(t, 1);
        o[2] = func_020a38e8(t, 2);
        o[3] = func_020a38e8(t, 3);
        o[4] = func_020a38e8(t, 4);
        o[5] = func_020a38e8(t, 5);
        o[6] = func_020a38e8(t, 6);
        o[7] = func_020a38e8(t, 7);
        o[8] = func_020a38e8(t, 8);
        break;
    case 1:
        t = func_020a370c(data_0211c404);
        o[0] = func_020a38e8(t, 0);
        o[1] = func_020a38e8(t, 1);
        o[2] = func_020a38e8(t, 2);
        o[3] = func_020a38e8(t, 3);
        o[4] = func_020a38e8(t, 4);
        o[5] = func_020a38e8(t, 5);
        o[6] = func_020a38e8(t, 6);
        o[7] = func_020a38e8(t, 7);
        o[8] = func_020a38e8(t, 8);
        break;
    case 2:
        t = func_020a370c(data_0211c410);
        o[0] = func_020a38e8(t, 0);
        o[1] = func_020a38e8(t, 1);
        o[2] = func_020a38e8(t, 0);
        o[3] = func_020a38e8(t, 3);
        o[4] = func_020a38e8(t, 4);
        o[5] = func_020a38e8(t, 3);
        o[6] = func_020a38e8(t, 0);
        o[7] = func_020a38e8(t, 1);
        o[8] = func_020a38e8(t, 0);
        break;
    }
    return t;
}
