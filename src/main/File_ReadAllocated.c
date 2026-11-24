#include "types.h"
extern void Mem_AllocHeap5(void);
extern void func_02042724(void);
extern u32 func_02049090(u32 a, u32 b, u32 c, void (*d)(void));
u32 File_ReadAllocated(u32 a, u32 b, u32 c, u32 d)
{
    return func_02049090(a, b, c, d ? Mem_AllocHeap5 : func_02042724);
}
