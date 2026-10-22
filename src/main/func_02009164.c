#include "types.h"
extern void func_02009364(u32, u32, u32, u32);
extern void func_020091fc(u32);
extern void func_0200667c(u32, void (*)(u32), u32);
extern void func_01ff8480(u32, u32, u32, u32);
void func_02009164(u32 ch, u32 a, u32 b, u32 size, void (*cb)(u32), u32 arg) {
    func_02009364(ch, a, size, 0);
    if (size == 0) {
        if (cb != 0) {
            cb(arg);
        }
        return;
    }
    func_020091fc(ch);
    if (cb != 0) {
        func_0200667c(ch, cb, arg);
        func_01ff8480(ch, a, b, (size >> 2) | 0xc4000000);
    } else {
        func_01ff8480(ch, a, b, (size >> 2) | 0x84000000);
    }
}
