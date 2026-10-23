#include "types.h"
typedef struct { u8 pad[0xc4]; s32 b0 : 1; s32 b1 : 1; s32 b2 : 1; s32 b3 : 1; } G;
typedef struct { u8 pad[0xc4]; u32 w; } G2;
extern G *data_0212eea8;
extern s32 func_0208f200();
extern void func_0208fc00(s32);
void func_02090e90(void)
{
    if (func_0208f200() == 0) return;
    if (data_0212eea8->b2 == 0) return;
    ((G2 *)data_0212eea8)->w = 0;
    func_0208fc00(0x1000);
}
