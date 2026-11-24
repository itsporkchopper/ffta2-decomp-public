#include "types.h"
typedef struct { u8 p0[0xd3]; u8 fd3; } G;
extern G *data_0212eea8;
extern s32 Map_IsInitialized();
extern void func_020d61f4();
void Map_SetLayerColorIntensity(s32 a, u8 b)
{
    Map_IsInitialized();
    switch (a) {
    case 0:
        data_0212eea8->fd3 = b;
        break;
    case 1:
    case 2:
        func_020d61f4(a, b);
        break;
    }
}
