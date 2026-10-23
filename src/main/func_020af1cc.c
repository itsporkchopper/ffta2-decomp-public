#include "types.h"
extern struct { u8 pad[0x76d]; u8 f76d; u8 pad2[0xf2]; u32 f860; u32 f0 : 1; u32 f1 : 1; u32 f2 : 1; u32 f3 : 1; u32 f4 : 1; u32 f5 : 1; u32 f6 : 1; u32 f7 : 1; u32 f8 : 1; } data_02130510;
extern void func_020adf88(void);
extern u32 func_0201db30(u32, void *, u32, u32);
extern void func_020aecb4(void);
extern void func_020a6bd4(void);
extern void func_020a6b64(u32);
extern void func_020a9190(void);
extern void func_020a90f8(u32);
void func_020af1cc(void)
{
    data_02130510.f8 = 1;
    data_02130510.f76d = 1;
    func_020adf88();
    data_02130510.f860 = func_0201db30(3, func_020aecb4, 0x2000, 0xaf);
    data_02130510.f7 = 1;
    data_02130510.f1 = 0;
    func_020a6bd4();
    func_020a6b64(0);
    data_02130510.f2 = 0;
    func_020a9190();
    func_020a90f8(1);
    data_02130510.f0 = 0;
    data_02130510.f3 = 0;
}
