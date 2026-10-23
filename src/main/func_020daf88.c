#include "types.h"

typedef struct { s32 f0; void *f4; } G;
extern G data_02131644;
extern s32 func_020e5c78(void);
extern void func_020e5cb8(void *);

void func_020daf88(void)
{
    if (data_02131644.f4 == 0) return;
    if (func_020e5c78() != 4) return;
    func_020e5cb8(data_02131644.f4);
}
