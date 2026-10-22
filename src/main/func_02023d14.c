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
extern void func_02114510(u32);
extern u32 func_020232b8(u32);

void func_02023d14(u32 a, u32 b)
{
    data_02127f14.a = a;
    func_02114510(b);
    data_02127f14.b = func_020232b8(data_02127f14.a);
    data_02127f14.c = 0;
    data_02127f14.d = 0;
}
