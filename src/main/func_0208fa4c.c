#include "types.h"
typedef struct { u32 p[3]; u32 f0c; u8 q[0x68 - 0x10]; u8 f68[0x5c]; s32 fc4; } G;
extern G *data_0212eea8;
extern s32 Map_IsInitialized(void);
extern void func_0208b7ec(void *, s32, s32);
extern void func_0208c3e4(void *);
s32 func_0208fa4c(s32 a, s32 b)
{
    if (Map_IsInitialized() == 0) return 0;
    if (((data_0212eea8->fc4 << 29) >> 31) != 0) return 0;
    func_0208b7ec(data_0212eea8, a, b);
    func_0208c3e4(data_0212eea8->f68);
    data_0212eea8->f0c |= 0x80;
    return 1;
}
