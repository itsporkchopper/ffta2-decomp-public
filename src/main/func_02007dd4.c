#include "types.h"

extern struct { u32 w0; u32 w4; } data_0211ec20;

extern u32 func_02007748(void);
extern u8 data_027e0000[];
extern char abs_00001000[];
extern char abs_00000400[];
extern char abs_027e1380[];

#pragma opt_propagation off
u32 func_02007dd4(u32 n)
{
    switch (n) {
    case 0:
        return 0x23e0000;
    case 2:
        if (data_0211ec20.w4 == 0 || (func_02007748() & 3) == 1) {
            return 0;
        }
        return 0x2700000;
    case 3:
        return 0x2000000;
    case 4: {
        u32 a = (u32)data_027e0000;
        s32 k = (s32)abs_00001000;
        s32 m = (s32)abs_00000400;
        u32 e = a + 0x3f80 - m;

        if (k == 0) {
            if (a < (u32)abs_027e1380) {
                a = (u32)abs_027e1380;
            }
            return a;
        }
        if (k < 0) {
            return (u32)abs_027e1380 - k;
        }
        return e - k;
    }
    case 5:
        return 0x27ff680;
    case 6:
        return 0x37f8000;
    }
    return 0;
}
#pragma opt_propagation reset
