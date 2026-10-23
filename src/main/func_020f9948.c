#include "types.h"
extern struct { u8 p[0x40]; u16 f40; u8 f42; u8 p2[5]; u8 f48; u8 f49; } data_02131bec;
extern void func_02001ec0(void *);
extern void func_02001f20(void *, void *, u32, u32, u32);
void func_020f9948(void)
{
    func_02001ec0(&data_02131bec);
    func_02001f20(&data_02131bec, &data_02131bec, 0, 0, 0);
    data_02131bec.f40 = 0x7fff;
    data_02131bec.f42 = 0x1f;
    data_02131bec.f48 = 0x10;
    data_02131bec.f49 = 0;
}
