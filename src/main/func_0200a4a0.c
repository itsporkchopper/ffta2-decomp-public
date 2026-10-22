#include "types.h"
typedef struct N { struct N *next; } N;
extern struct { N *f0; u32 f4; N *f8; N *fc; N *f10; } data_0211ed80;
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
N *func_0200a4a0(void) {
    u32 s = func_02008b2c();
    N *h = data_0211ed80.f0;
    N *nx;
    if (h == 0) {
        func_02008b40(s);
        return 0;
    }
    nx = h->next;
    data_0211ed80.f0 = nx;
    if (nx == 0) data_0211ed80.f10 = 0;
    func_02008b40(s);
    return h;
}
