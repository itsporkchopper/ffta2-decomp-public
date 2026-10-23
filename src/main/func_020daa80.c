#include "types.h"

typedef struct { u8 pad[4]; s32 f4; } T;
extern s32 func_020e6010(s32);
extern void func_020e5354(void);

s32 func_020daa80(T *t)
{
    s32 r = func_020e6010(t->f4);
    func_020e5354();
    return r;
}
