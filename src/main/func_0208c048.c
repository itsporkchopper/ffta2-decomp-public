#include "types.h"
typedef struct {
    u16 h0, h2;
    u8 p4[8];
    u32 f1 : 1; u32 f1b : 1; u32 f2 : 1; u32 f3 : 1; u32 f4 : 1; u32 f5 : 1; u32 f6 : 1; u32 f7 : 1; u32 f8 : 24;
    u8 p10[0x20];
    u32 f30;
    u8 p34[0x98];
    u32 fcc;
    u32 fd0;
    u32 fd4;
    u32 fd8;
    u32 fdc;
    u16 he0;
    u16 he2;
    u16 he4;
    u8 pe6[0xc4];
    u16 h1aa;
    u32 f1ac;
} G;
extern G *data_0212eea8;
extern void func_02009594(void *, s32, s32);
extern void func_0208b7ec(G *, s32, s32);
extern void func_020d7014(void *);
void func_0208c048(void)
{
    if (data_0212eea8 == 0) return;
    func_02009594((u8 *)data_0212eea8 + 0x20, 0, 0xf0);
    func_0208b7ec(data_0212eea8, 0x180, 0xb0);
    data_0212eea8->f30 = 0x1000;
    data_0212eea8->fcc = 0;
    func_020d7014((u8 *)data_0212eea8 + 0xd0);
    data_0212eea8->fd4 = 0;
    data_0212eea8->fdc = 0x2a000;
    data_0212eea8->he0 = 0x2e00;
    data_0212eea8->he4 = 0x1000;
    data_0212eea8->f1 = 1;
    data_0212eea8->f2 = 1;
    data_0212eea8->f3 = 1;
    data_0212eea8->f4 = 1;
    data_0212eea8->f6 = 1;
    data_0212eea8->f7 = 1;
    data_0212eea8->h0 = 0;
    data_0212eea8->h2 = 0xffff;
    data_0212eea8->f1ac = 0;
    data_0212eea8->h1aa = 0;
}
