#include "types.h"
extern void func_ov007_0213a0e4(void *a);
void func_ov007_0213a268(u8 *a, u32 b) {
    if (b < 4) {
        a[0x87] = b;
        func_ov007_0213a0e4(a);
    }
}
