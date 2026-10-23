#include "types.h"
typedef struct { u32 a, b; } E;
typedef struct { E e[5]; u8 pad[0x10]; u32 f38; u8 pad2[8]; u16 f44; s8 f46; } Q;
extern void *func_0203a750(s32 a, s32 b);
extern void *func_020427d8(void *a);
extern void func_02009594(void *p, s32 v, s32 n);
extern void func_0203a788(u32 a, s32 b, s32 c, s32 d);
extern u32 *func_0201db30(s32 a, void *b, s32 c, s32 d);
extern void func_020ebef4(void *a, s32 b);
extern void func_02070074(void);
void func_020700dc(Q *q)
{
    void *r5;
    q->f44 |= 1;
    q->f46 = q->f46 + 1;
    if (q->f38 == 0) {
        r5 = func_0203a750(0x10, 0x100);
        q->f38 = (u32)func_020427d8(r5);
        func_02009594((void *)q->f38, 0, (s32)r5);
        *(Q **)(q->f38 + 0x2d0) = q;
        func_0203a788(q->f38, 0, 0x100, 0);
        func_0201db30(0xc, func_02070074, 0x400, 0xa9)[2] = (u32)q;
    }
    func_020ebef4((u8 *)q + 0x28, 0);
}
