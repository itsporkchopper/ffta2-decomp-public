#include "types.h"

typedef struct { u32 a; u32 b; u32 c; u32 d; } G;
extern G data_ov015_02133680;
extern s32 func_ov015_02133164(void *a, void *b);
extern u32 func_020b1cfc(s32 a, s32 b, void *c, void *d);

void func_ov015_021334c4(void)
{
    struct { u32 a; u32 b; u32 c; } s;
    s.b = data_ov015_02133680.b;
    s.c = data_ov015_02133680.c;
    data_ov015_02133680.d = func_020b1cfc(0, 0x94, func_ov015_02133164, &s);
}
