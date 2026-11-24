#include "types.h"

typedef struct { void *a[16]; u32 f40; u32 f44; } H;
typedef struct { u32 f0; void *e[128]; } TT;
extern TT *data_02128f34;
extern H *data_02128f30;
extern void *Mem_AllocTailByCategory(s32, s32);
extern void func_02039574(void *, void *);

void func_02038dd0(s32 id)
{
    s32 i;
    if (data_02128f34->e[id] == 0) return;
    i = 0;
    {
        H *h = data_02128f30;
        goto cond;
body:
        if (h->a[i] == 0) {
            data_02128f30->a[i] = Mem_AllocTailByCategory(0x78, 0);
            func_02039574(data_02128f30->a[i], data_02128f34->e[id]);
            return;
        }
        i++;
cond:
        if (i < 0x10) goto body;
    }
}
