#include "types.h"
typedef struct { u8 pad0[0x1c]; u32 f1c; u32 f20; u32 f24; u32 f28; u8 pad2c[0xc]; u32 f38; u32 f3c; u8 pad40[0x104 - 0x40]; void *f104; u8 pad108[0x10c - 0x108]; u8 o10c[8]; u32 f114; } G;
extern G data_02120b20;
extern u8 data_02121160[];
extern struct { u32 f0; } data_02121140;
extern u32 data_0211e9c8[];
extern void func_0200f534(void);
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_SleepThread(void *);
extern void MI_StopDma(u32);
extern BOOL func_0200ff74(void *);
extern void func_02010440(void);
extern void func_0200f2c8(void *);
extern void func_0201024c(void *);
void func_020102e4(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g) {
    u8 *r4 = data_02121160;
    G *p = &data_02120b20;
    u32 irq;
    func_0200f534();
    irq = OS_DisableInterrupts();
    goto cond;
body:
    OS_SleepThread(p->o10c);
cond:
    if ((((volatile G *)p)->f114 & 4) != 0) goto body;
    p->f114 |= 4;
    p->f38 = e;
    p->f3c = f;
    OS_RestoreInterrupts(irq);
    p->f28 = a;
    p->f20 = c;
    p->f1c = b + data_02121140.f0;
    p->f24 = d;
    if (a <= 3) {
        MI_StopDma(a);
    }
    if (func_0200ff74(r4) != 0) {
        if (g != 0) return;
        func_02010440();
        return;
    }
    if (g != 0) {
        func_0200f2c8((void *)func_0201024c);
        return;
    }
    p->f104 = (void *)data_0211e9c8[1];
    func_0201024c(p);
}
