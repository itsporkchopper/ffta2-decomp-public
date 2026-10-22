#include "types.h"
typedef struct {
    u8 pad[0x2ec];
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
} O;
extern u32 func_ov007_02138ba4(u8 *a, u8 *b);
extern u32 func_ov007_0213d28c(u8 *a, u8 *b);
extern u16 func_ov007_0213bc98(u8 *a);
u32 func_ov007_0213dca8(u8 *a, u8 *b)
{
    if (a == 0) return 0;
    switch (a[0x7c]) {
    case 1:
    case 2:
    case 3:
    case 5:
        break;
    case 0:
        return func_ov007_02138ba4(a, b);
    case 4:
        return func_ov007_0213d28c(a, b);
    case 6: {
        u8 v = a[0x85];
        if (b != 0) {
            u16 r;
            if (((O *)a)->b2 != 0) {
                r = a[0x309];
            } else {
                r = func_ov007_0213bc98(a);
            }
            *(u16 *)(b + 2) = r;
            b[0] = v;
        }
        a[0x85] = 0;
        if (v != 0) return 1;
        break;
    }
    }
    return 0;
}
