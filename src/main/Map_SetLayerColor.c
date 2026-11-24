#include "types.h"
typedef struct { u8 p0[0xd0]; u8 f0, f1, f2; } G;
extern G *data_0212eea8;
extern s32 Map_IsInitialized();
extern void func_020d6188();
void Map_SetLayerColor(s32 a, s32 b)
{
    Map_IsInitialized();
    switch (a) {
    case 0:
        data_0212eea8->f0 = b & 0x1f;
        data_0212eea8->f1 = (b & 0x3e0) >> 5;
        data_0212eea8->f2 = (b & 0x7c00) >> 10;
        break;
    case 1:
    case 2:
        func_020d6188(a, b);
        break;
    }
}
