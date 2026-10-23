#include "types.h"

typedef struct { u16 f0; u16 f2; } R;
extern R *func_020cb850(void);
extern s32 func_020d0bf8(u32);

s32 func_02106954(s32 a)
{
    u32 h;
    s32 f;
    if (a == 0) return 0;
    h = func_020cb850()->f2;
    f = 0;
    if (h != 0) {
        if (func_020d0bf8(h) == 0) return 0;
        f = 1;
    }
    if (f == 0) return 0;
    return 1;
}
