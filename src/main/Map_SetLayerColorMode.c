#include "types.h"
typedef struct { u8 p0[0xcc]; s32 fcc; } G;
extern G *data_0212eea8;
extern s32 Map_IsInitialized();
extern void func_020d6170();
void Map_SetLayerColorMode(s32 a, s32 b)
{
    Map_IsInitialized();
    switch (a) {
    case 0:
        data_0212eea8->fcc = b;
        break;
    case 1:
        func_020d6170(a, b);
        break;
    }
}
