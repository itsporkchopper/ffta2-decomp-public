#include "types.h"
typedef struct { u16 a, b; } Pt;
typedef struct { u8 p[0x14]; Pt p14, p18; } Q;
extern Q *func_020d3a48(void);
extern void func_02009594(void *, s32, s32);
void func_020d3b50(Pt *a)
{
    Q *q = func_020d3a48();
    if (a != 0) {
        q->p14 = a[0];
        q->p18 = a[1];
        if (q->p14.a == 0) {
            q->p14.a = 0xffff;
        }
    } else {
        func_02009594(&q->p14, 0, 8);
    }
}
