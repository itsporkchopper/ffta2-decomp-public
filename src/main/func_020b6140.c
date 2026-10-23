#include "types.h"

extern BOOL func_020b5110(void *r);
extern s32 func_020b59a8(u32 a, u32 b, s32 c);

s32 func_020b6140(u8 *r, s32 id)
{
    u32 v;

    if (r == 0) {
        return 0;
    }
    v = r[5];
    if (func_020b5110(r) != 0) {
        switch (id) {
        case 0x53: case 0x54: case 0x55: case 0x56: case 0x57: case 0x58:
        case 0xb3: case 0xb4:
            v = 0;
            break;
        }
    }
    return func_020b59a8(v, r[6], id);
}
