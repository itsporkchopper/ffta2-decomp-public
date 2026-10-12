#include "types.h"
extern u8 *data_ov004_0213e0c0;
extern void func_0201dcf4(u32 o);
extern void func_0201dd54(u32 o);
void func_ov004_021339a4(u32 x) {
    u32 o = *(u32 *)(data_ov004_0213e0c0 + 0xa000 + 0x4dc);
    if (o == 0) return;
    if (x != 0) {
        func_0201dcf4(o);
    } else {
        func_0201dd54(o);
    }
}
