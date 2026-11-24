#include "types.h"
extern u8 *gAuction;
extern void func_ov004_02133f60(u16 *map, s32 x, s32 y, u16 val, u16 base);
void func_ov004_02134178(s32 a, s32 b) {
    u16 *m = *(u16 **)(gAuction + 0x60);
    func_ov004_02133f60(m, 8, 1, a + 1, 0x290);
    func_ov004_02133f60(m, 0xa, 1, b, 0x290);
}
