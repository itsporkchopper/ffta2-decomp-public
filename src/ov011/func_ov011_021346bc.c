#include "types.h"

extern s32 func_0208ac10(void);
extern void *func_0201f134(s32, s32, s32, s32);
extern void func_02009594(void *, s32, s32);

s32 func_ov011_021346bc(u8 *self, s32 n) {
    if (*(void **)(self + 0x218) == 0) {
        s32 t = 7;
        if (func_0208ac10() == 7) {
            t = 5;
        }
        *(void **)(self + 0x218) = func_0201f134(t, n >= 0 ? n : -n, 2, 0);
    }
    func_02009594(*(void **)(self + 0x218), 0, n);
    return 0;
}
