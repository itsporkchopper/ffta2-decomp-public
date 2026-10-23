#include "types.h"
extern u8 *func_020672ec(void);
extern void func_0209097c(s32 *a, s32 *b);
extern void func_020909e4(s32 *a, s32 *b);
typedef struct { s32 a, b; } P;
void func_0206ef78(void)
{
    s32 a, b;
    func_0209097c(&a, &b);
    (*(P **)(func_020672ec() + 0x9d98))->a = a;
    (*(P **)(func_020672ec() + 0x9d98))->b = a + b;
    func_020909e4(&a, &b);
    (*(P **)(func_020672ec() + 0x9d9c))->a = a;
    (*(P **)(func_020672ec() + 0x9d9c))->b = a + b;
}
