#include "types.h"
extern s32 func_0201eac8(void);
extern s32 func_0201eae8(void);
extern s32 func_0201ead8(void);
extern s32 func_020ca450(void);
extern s32 func_0208f048(void);
extern void func_0209fda8(u8 *self, s32 a);
extern void func_020a0024(u8 *self, s32 a, s32 b, s32 c);
extern void func_0209fe7c(u8 *self);
void func_0209fcd8(u8 *self) {
    s32 a = func_0201eac8();
    s32 b = func_0201eae8();
    s32 c = func_0201ead8();
    s32 d = func_020ca450();
    if (self[4] == 0) return;
    if (self[3] != 0) return;
    if (func_0208f048() == 0 || self[0] == 0) return;
    if (self[0] == 3) {
        func_0209fda8(self, a);
    } else {
        if (self[0] != 4 && !((a & 0xf0) == 0 && d == 0)) {
            if (self[0] != 5) self[0] = 1;
            func_020a0024(self, b, c, d);
        }
        if (self[0] == 1) func_0209fe7c(self);
    }
    if (self[1] >= 0x29) self[1] = 0;
    else self[1] = self[1] + 1;
}
