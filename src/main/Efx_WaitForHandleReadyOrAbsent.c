#include "types.h"
typedef struct { u8 p[0xc]; void (*f)(u32); } O;
extern BOOL Efx_IsHandleReadyOrAbsent(u32 a);
void Efx_WaitForHandleReadyOrAbsent(u32 a, O *o)
{
    do { o->f(1); } while (Efx_IsHandleReadyOrAbsent(a) == 0);
}
