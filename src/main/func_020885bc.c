#include "types.h"

extern void func_020a3d54(void);
extern s32 func_020cae38(void);
extern s32 func_02084a08(void);
extern s32 func_0201f568(void);
extern s32 func_0204bb00(s32 a, s32 b);
extern s32 func_020a3ef4(void);

s32 func_020885bc(void)
{
    s32 a;
    s32 b;

    func_020a3d54();
    a = func_020cae38();
    b = func_02084a08();
    if (func_0201f568() == 7) {
        if (func_0204bb00(0x27b, 0) == 0) {
            return 0;
        }
    }
    return func_020a3ef4() != 0 && a != 0 && b != 0;
}
