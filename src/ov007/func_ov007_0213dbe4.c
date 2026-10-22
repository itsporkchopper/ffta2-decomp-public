#include "types.h"
extern void func_02009594(void *p, u32 v, u32 n);
extern void func_ov007_0213d2c4(u8 *a, u8 *b);
u32 func_ov007_0213dbe4(u8 *a, u8 *b)
{
    if (a == 0 || b == 0) return 0;
    func_02009594(b, 0, 2);
    if (a[0x7c] == 4) {
        func_ov007_0213d2c4(a, b);
    } else {
        return 0;
    }
    return 1;
}
