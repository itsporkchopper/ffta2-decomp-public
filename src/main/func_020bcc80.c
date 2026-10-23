#include "types.h"
extern void func_020bccb0(u32 x, u32 y);
extern void func_020bcbdc(u32 m, u32 x, u32 y);
void func_020bcc80(u32 a, u32 x, u32 y) {
    func_020bccb0(x, y);
    func_020bcbdc((u8)(a & 7), x, y);
}
