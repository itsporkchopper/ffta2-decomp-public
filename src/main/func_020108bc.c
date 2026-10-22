#include "types.h"
extern BOOL func_02010904(void);
extern u32 func_020108e0(void);
u32 func_020108bc(void) {
    u32 r = 0;
    if (func_02010904() != 0) {
        r = func_020108e0();
    }
    return r;
}
