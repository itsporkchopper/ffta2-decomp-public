#include "types.h"
typedef struct { u32 a, b, c, d, e, f, g; } G;
extern G data_02129960;
extern s32 func_020f97d8(void);
void func_0204a3cc(u32 p, u32 a, u32 b)
{
    if (func_020f97d8() == 0 || p == 0) {
        data_02129960.b = 0;
        return;
    }
    data_02129960.b = 1;
    data_02129960.a = a;
    data_02129960.g = b;
}
