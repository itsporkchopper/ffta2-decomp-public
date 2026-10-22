#include "types.h"
extern s32 func_0200a360(void);
extern s32 func_0200a39c(void);
s32 func_0200a3d8(void) {
    s32 a = func_0200a360();
    return 0x100 - a - func_0200a39c();
}
