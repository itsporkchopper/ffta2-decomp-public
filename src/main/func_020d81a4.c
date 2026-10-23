#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern u8 *func_020672ec(void);
extern void *func_0205d828(void *, s32);
typedef struct { u8 pad[0x208]; u32 f208; } S;
extern const char data_0211dc7c[];
extern u32 func_02064d9c(void *);
s32 func_020d81a4(S *s)
{
    s32 a;
    func_01ff9218(s, data_0211dc7c, &a);
    s->f208 = func_02064d9c(func_0205d828(func_020672ec() + 0x1b8 + 0x9c00, a));
    return 2;
}
