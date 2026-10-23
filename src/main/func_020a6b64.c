#include "types.h"
typedef struct { u8 p0[0x6d0]; s32 f6d0; } G;
extern G data_02130510;
typedef struct { u8 p[0xc2]; u16 fc2; } H;
extern H data_02130b10;
extern u8 data_02130be0[];
extern void func_0205361c(void *p);
void func_020a6b64(u16 v)
{
    if (data_02130510.f6d0 != -1) func_0205361c(data_02130be0);
    data_02130b10.fc2 = v;
}
