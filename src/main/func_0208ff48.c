#include "types.h"
typedef struct { u8 p0[0xc8]; u32 f0 : 1; } G;
extern G *data_0212eea8;
extern s32 func_0208f048();
extern void func_020d6224();
void func_0208ff48(s32 a, u8 b)
{
    func_0208f048();
    switch (a) {
    case 0:
        data_0212eea8->f0 = b;
        break;
    case 1:
    case 2:
        func_020d6224(a, b);
        break;
    }
}
