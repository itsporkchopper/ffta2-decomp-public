#include "types.h"
extern void func_02094264();
extern void func_020943ec();
extern void func_0206ef60();
extern u32 func_02094160();
extern void func_0209420c();
void func_02094458(s32 a, u32 b)
{
    if (a != 0) {
        func_02094264(b);
        return;
    }
    if (b == 0xff) {
        func_020943ec();
        func_0206ef60();
        return;
    }
    func_0209420c(func_02094160(b));
}
