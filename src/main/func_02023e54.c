#include "types.h"

typedef struct {
    u32 a;
    u32 b;
    u8 c;
    u8 pad[3];
    u32 d;
    u32 e;
} G;

extern G data_02127f14;
extern u32 func_020232b8(u32);
extern s32 func_02023f40(void);
extern s32 func_02023424(u32, u32, u32, u32);
extern void EfxMap_StartSequence(u32, u32);

void func_02023e54(G *g)
{
    data_02127f14.b = func_020232b8(data_02127f14.a);
    goto cond;
body:
    ((void (*)(u32))g->d)(1);
cond:
    if (func_02023f40() != 2) goto body;
    if (func_02023424(0, 0, 0, data_02127f14.b) != 0) {
        EfxMap_StartSequence(data_02127f14.b, data_02127f14.c);
    }
}
