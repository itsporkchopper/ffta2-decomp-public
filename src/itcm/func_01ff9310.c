#include "types.h"

extern void func_02006190(void);
extern void func_020061c4(s32, s32, s32);
extern void func_02006230(void);
extern void func_02087d20(s32, s32, s32);

void func_01ff9310(s32 a, s32 b, s32 c) {
    func_02006190();
    func_020061c4(a, b, c);
    func_02006230();
    func_02087d20(a, b, c);
}
