#include "types.h"
extern void func_02009594(void *p, s32 v, s32 n);
extern void func_020a0798(void);
extern void func_020a0670(s32 a);
void func_0209fbb0(u8 *self) {
    func_02009594(self, 0, 0x1c);
    self[2] = 8;
    self[4] = 1;
    self[5] = 0;
    *(s32 *)(self + 0x18) = 0;
    func_020a0798();
    func_020a0670(1);
}
