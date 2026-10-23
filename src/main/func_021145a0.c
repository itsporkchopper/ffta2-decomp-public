#include "types.h"
extern struct { u8 pad[0x28]; u32 f28; u32 f2c; u32 padx[3]; u32 f3c; u32 f40; } data_02132f3c;
extern u8 data_02132eb4[];
extern u8 data_02132f80[];
typedef struct { u8 pad[8]; u32 f8; u32 fc; } Obj;
extern void *func_02086094(s32, s32);
extern Obj *func_020861a0(void *, s32, s32);
extern void func_02085864(void *, void *);
void func_021145a0(void)
{
    Obj *o;
    if (data_02132f3c.f3c != 0) return;
    data_02132f3c.f3c = (u32)func_02086094(5, 0x23000);
    data_02132f3c.f40 = 0x23000;
    o = func_020861a0(data_02132eb4, 4, 0x14);
    o->f8 = data_02132f3c.f3c;
    o->fc = data_02132f3c.f40;
    func_02085864(o, data_02132f80);
}
