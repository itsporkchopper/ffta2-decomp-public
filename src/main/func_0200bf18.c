#include "types.h"
typedef struct N N;
struct N { u32 key; N *next; };
extern N *data_02120948;
extern u32 func_0200b9c8(void *, u32);
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
N *func_0200bf18(void *a, u32 b) {
    u32 key = func_0200b9c8(a, b);
    u32 irq = func_02008b2c();
    N *n = data_02120948;
    while (n != 0 && n->key != key) n = n->next;
    func_02008b40(irq);
    return n;
}
