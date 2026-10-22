#include "types.h"
extern struct { u32 a; u32 b; } *data_021208c0;
extern void func_02007b44(void *, u32);
u32 func_0200a618(void) {
    func_02007b44(data_021208c0, 4);
    return data_021208c0->a;
}
