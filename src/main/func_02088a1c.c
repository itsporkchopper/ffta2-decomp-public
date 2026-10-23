#include "types.h"

extern s32 func_020cae38(void);
extern s32 func_020a9fd4(void);
extern s32 func_020a2a14(s32 a);

s32 func_02088a1c(void)
{
    s32 a = func_020cae38();
    s32 b = func_020a9fd4();
    if (a != 0 && b != 0) {
        if (func_020a2a14(2) != 0) {
            return 1;
        }
    }
    return 0;
}
