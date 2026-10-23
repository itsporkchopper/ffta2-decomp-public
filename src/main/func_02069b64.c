#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern s32 func_02089508(void);
s32 func_02069b64(S *self)
{
    self->f208 = func_02089508() == 2;
    return 2;
}
