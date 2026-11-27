#include "types.h"
typedef struct { u8 p0[0x11]; u8 f11; } Q;
extern s32 func_02091de4(s32);
extern s32 func_02091c6c(s32);
extern Q *SaveData_GetSceneLoadParameters(void);
extern s32 func_0209177c(void);
extern void func_02091f30(void);
s32 func_02091f4c(s32 a)
{
    s32 r;
    Q *q;
    r = 0;
    if (a != 0xe) r = func_02091de4(a);
    if (a <= 4) {
        if (a < 1) goto fail;
        if (a != 1 && a != 3 && a != 4) goto fail;
    } else if (a != 0xe) goto fail;
    r = func_02091c6c(r);
    if (r != 0x10) goto fail;
    q = SaveData_GetSceneLoadParameters();
    if (func_0209177c() == 2 && q->f11 != 0) {
        func_02091f30();
        return 1;
    }
    return func_02091de4(5);
fail:
    return r;
}
