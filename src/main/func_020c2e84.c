#include "types.h"
typedef struct { u8 pad[0xc93c]; s8 f; } B;
typedef struct { u32 f0 : 1; } F;
typedef struct { u8 pad[0xc]; s32 fc; s32 f10; s32 f14; s32 f18; s32 f1c; s32 f20; } G;
typedef struct { G *p; G *q; } P;
extern F data_02131170;
extern P data_02131168;
extern B *func_020672ec(void);
extern void func_02070174(void *);
extern void func_0201dfac(u32);
extern void func_0201ffe8(s32);
extern void func_0201f188(void *);
extern void func_0203a800(s32);
void func_020c2e84(void)
{
    func_02070174((u8 *)func_020672ec() + 0xc46c);
    if ((u32)data_02131170.f0 != 0) {
        func_0201dfac(*(u32 *)&data_02131170);
        data_02131170.f0 = 0;
    }
    if (data_02131168.p != 0) {
        if (data_02131168.p->fc != 0) func_0201ffe8(data_02131168.p->fc);
        if (data_02131168.p->f10 != 0) func_0201f188((void *)data_02131168.p->f10);
        if (data_02131168.p->f20 != 0) func_0203a800(data_02131168.p->f20);
        if (data_02131168.p->f18 != 0) func_0201f188((void *)data_02131168.p->f18);
        if (data_02131168.p->f14 != 0) func_0201f188((void *)data_02131168.p->f14);
        if (data_02131168.p->f1c != 0) func_0201f188((void *)data_02131168.p->f1c);
        func_0201f188(data_02131168.p);
        data_02131168.p = 0;
        func_020672ec()->f--;
    }
    if (data_02131168.q != 0) {
        data_02131168.p = data_02131168.q;
        data_02131168.q = 0;
        func_020c2e84();
    }
    data_02131168.q = 0;
}
