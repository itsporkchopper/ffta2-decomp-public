#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern u8 *Battle_GetContext(void);
extern void func_02082a98(u8 *p);
extern void func_0205797c(u8 *p, s32 a);
extern s32 func_02061488(u8 *p, s32 a);
s32 func_020691e8(S *self)
{
    func_02082a98(Battle_GetContext());
    func_0205797c(Battle_GetContext() + 0x1b8 + 0x9c00, 0x32);
    self->f208 = func_02061488(Battle_GetContext() + 0x1b8 + 0x9c00, 1);
    return 2;
}
