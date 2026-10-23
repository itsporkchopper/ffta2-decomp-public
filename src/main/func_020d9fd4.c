#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern const char data_0211de4c[];
extern u8 *func_020672ec(void);
typedef struct G { u8 pad[0xc458]; u8 b0 : 1; } G;
s32 func_020d9fd4(void *s)
{
    s32 a;
    func_01ff9218(s, data_0211de4c, &a);
    ((G *)func_020672ec())->b0 = a;
    return 2;
}
