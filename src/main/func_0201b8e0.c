#include "types.h"

typedef struct {
    u8 pad0[8];
    void *f8;
    void *fc;
} N;

typedef struct {
    u8 pad0[0xc];
    u8 list[0x18];
} E;

extern E data_02124224[];
extern N *NNS_FndGetNextListObject(void *list, void *prev);
extern void NNS_FndRemoveListObject(void *list, void *n);
extern void func_0201c520(void *p);

void *func_0201b8e0(u32 idx, N *dst)
{
    E *e = &data_02124224[idx];
    N *n = NNS_FndGetNextListObject(e->list, 0);
    if (n == 0) {
        return 0;
    }
    NNS_FndRemoveListObject(e->list, n);
    n->fc = dst;
    *(N **)((u8 *)dst + 8) = n;
    func_0201c520(n->f8);
    return n->f8;
}
