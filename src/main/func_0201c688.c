#include "types.h"
typedef struct S { u32 f0; u8 f4[1]; } S;
extern u32 func_0201b19c(u32 a, u32 b, u32 c);
extern void func_0201c644(void);
extern void NNS_FndAppendListObject(void *l, u32 n);
u32 func_0201c688(S *s)
{
    u32 n = func_0201b19c(s->f0, 0x14, 4);
    if (n == 0) return 0;
    func_0201c644();
    NNS_FndAppendListObject(s->f4, n);
    return 1;
}
