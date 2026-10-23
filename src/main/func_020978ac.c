#include "types.h"

typedef struct { s32 w[6]; } B;
extern u8 data_0212efb8[];
extern void func_02009594(void *, s32, s32);
extern void func_0204af24(void *, void *);

u8 *func_020978ac(s32 a)
{
    s32 v;
    B b;
    v = a;
    func_02009594(&b, 0, 0x18);
    b.w[0] = 2;
    b.w[2] = (s32)&v;
    b.w[3] = 0;
    func_0204af24(data_0212efb8, &b);
    return data_0212efb8;
}
