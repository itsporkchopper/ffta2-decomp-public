#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern s32 func_020adb74(void);
s32 func_02069ca4(S *self)
{
    self->f208 = func_020adb74();
    return 2;
}
