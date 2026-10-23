#include "types.h"
extern struct { u8 pad[0x14]; u8 *f14; u8 *f18; } data_0212e4b0;
extern void func_02009650(void *, void *, u32);
extern void func_02084284(void);
void func_02084738(s32 m)
{
    if (m == 0) {
        func_02009650(data_0212e4b0.f18 + 0x80, data_0212e4b0.f14, 8);
    } else if (m == 1) {
        func_02009650(data_0212e4b0.f18, data_0212e4b0.f14, 8);
    } else if (m == 2) {
        func_02009650(data_0212e4b0.f18 + 0x88, data_0212e4b0.f14, 8);
    } else {
        return;
    }
    func_02084284();
}
