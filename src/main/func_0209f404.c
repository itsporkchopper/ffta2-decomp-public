#include "types.h"
extern void func_02094160(s32 a);
extern void func_0206d598(void);
s32 func_0209f404(u8 *self, u8 *cmd) {
    func_02094160(cmd[2]);
    func_0206d598();
    return 0x10;
}
