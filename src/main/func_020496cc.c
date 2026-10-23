#include "types.h"
typedef struct { u8 p[0xc]; void (*f)(u32); } O;
extern BOOL func_020496fc(u32 a);
void func_020496cc(u32 a, O *o)
{
    do { o->f(1); } while (func_020496fc(a) == 0);
}
