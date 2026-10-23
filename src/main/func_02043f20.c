#include "types.h"
extern void func_02001db8(s32 *a, s32 *b, s32 *c, s32 *dst);
extern s32 func_020016b8(s32 *src, s32 *dst);
extern void func_020437f0(void *self, s32 *m);
void func_02043f20(void *self, s32 *a, s32 *b, s32 *c) {
    s32 m[12];
    func_02001db8(a, b, c, m);
    m[11] = 0;
    m[10] = 0;
    m[9] = 0;
    func_020016b8(m, m);
    func_020437f0(self, m);
}
