#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void func_01ff9218(void *, const char *, ...);

typedef struct { u16 pad0[5]; u16 pad : 3; u16 f3 : 1; } X;
extern const char data_0211d4c8[];
extern X *data_02131168;
s32 func_020c2798(S *s)
{
    s32 a;
    func_01ff9218(s, data_0211d4c8, &a);
    if (a != 0) {
        data_02131168->f3 = 1;
    } else {
        data_02131168->f3 = 0;
    }
    return 2;
}
