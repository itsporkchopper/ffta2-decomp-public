#include "types.h"
extern u8 *func_020672ec(void);
extern s32 func_020643e8();
BOOL func_020941b8(void)
{
    s32 r = 0;
    s32 t;
    if (*(s32 *)(func_020672ec() + 0x3dd0) == 0) {
        if (func_020672ec() == 0) {
            t = 1;
        } else {
            t = func_020643e8(func_020672ec() + 0x1b8 + 0x9c00);
        }
        if (t != 0) r = 1;
    }
    return r != 0;
}
