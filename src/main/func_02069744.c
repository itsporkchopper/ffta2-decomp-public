#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern const char data_0211c568[];
extern void func_01ff9218(void *, const char *, ...);
extern s32 func_02062140(s32 a);
s32 func_02069744(S *self)
{
    s32 a;
    func_01ff9218(self, data_0211c568, &a);
    self->f208 = func_02062140(a);
    return 2;
}
