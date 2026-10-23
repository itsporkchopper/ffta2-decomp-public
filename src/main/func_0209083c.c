#include "types.h"
typedef struct { u8 *p; u32 pad[3]; } T;
typedef struct { u8 p0[8]; u8 f8; } L;
typedef struct { u8 p0[0xc]; u32 : 4; s32 f : 1; u8 p1[0xf0 - 0x10]; u8 p2[0x10]; L *f100; u8 p3[8]; T *f10c; } G;
extern G *data_0212eea8;
extern s32 func_0208f200();
extern BOOL func_020907e8();
void func_0209083c(void)
{
    u8 i;
    if (func_0208f200() == 0) return;
    if (data_0212eea8->f == 0 || data_0212eea8->f100 == 0) return;
    i = 0;
    goto cond;
body:
    func_020907e8(*data_0212eea8->f10c[i].p);
    i = i + 1;
cond:
    if (i < data_0212eea8->f100->f8) goto body;
}
