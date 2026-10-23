#include "types.h"

typedef struct { u32 f0; u32 f4; } H;
extern H data_02132400;

void func_0210691c(s32 a)
{
    u32 v;
    switch (a) { default: v = 0; break; case 0: v = 1; }
    data_02132400.f4 = v;
}
