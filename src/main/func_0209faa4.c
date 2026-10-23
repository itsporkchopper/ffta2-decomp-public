#include "types.h"
extern void *func_02094160(s32 a);
extern void func_0206e100(void);
s32 func_0209faa4(u8 *self, u8 *cmd) {
    void *p = func_02094160(cmd[2]);
    func_0206e100();
    *(void **)(self + 8) = p;
    return 0x1c;
}
