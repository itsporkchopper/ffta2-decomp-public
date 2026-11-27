#include "types.h"
extern u8 *Battle_GetContext(void);
extern void func_0209097c(s32 *a, s32 *b);
extern void func_020909e4(s32 *a, s32 *b);
typedef struct { s32 a, b; } P;
void Battle_SetUnusedMapGraphicsRangeBounds(void)
{
    s32 a, b;
    func_0209097c(&a, &b);
    (*(P **)(Battle_GetContext() + 0x9d98))->a = a;
    (*(P **)(Battle_GetContext() + 0x9d98))->b = a + b;
    func_020909e4(&a, &b);
    (*(P **)(Battle_GetContext() + 0x9d9c))->a = a;
    (*(P **)(Battle_GetContext() + 0x9d9c))->b = a + b;
}
