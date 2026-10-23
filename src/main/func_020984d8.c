#include "types.h"

typedef struct { u32 pad : 10; s32 f : 1; } Fl;
extern s32 func_020ba3b4(s32, s32, s32, s32);
extern Fl *func_020bca7c(void);

BOOL func_020984d8(s32 n)
{
    if (n < 0) {
        n = 12 - func_020ba3b4(4, 0, 0, 0);
        n -= func_020ba3b4(1, 0, 0, 0);
        if (n > 6) n = 6;
    }
    if (func_020bca7c()->f) {
        n -= 3;
    }
    return n > func_020ba3b4(2, 1, 0, 0);
}
