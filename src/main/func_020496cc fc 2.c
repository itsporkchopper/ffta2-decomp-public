#include "types.h"
typedef struct { u8 p[0xc]; void (*f)(u32); } O;
extern BOOL func_02049(u32 a);
void func_020496cc fc 2(u32 a, O *o)
{
    do { o->f(1); } while (func_02049(a) == 0);
}
