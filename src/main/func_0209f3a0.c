#include "types.h"
extern void func_02091abc(s32 a);
extern void func_02091ae4(s32 a);
extern void func_0208ac20(s32 a);
s32 func_0209f3a0(u8 *self, u8 *cmd) {
    func_02091abc(cmd[3]);
    func_02091ae4(0);
    func_0208ac20(1);
    return 0x10;
}
