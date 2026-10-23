#include "types.h"

typedef struct {
    u32 pad : 9;
    s32 f : 1;
} W;

extern void func_02009594(void *p, u32 v, u32 n);
extern W *func_020bca7c(void);

void func_020ba308(void *p)
{
    if (func_020bca7c()->f) return;
    if (p == 0) return;
    func_02009594(p, 0, 4);
}
