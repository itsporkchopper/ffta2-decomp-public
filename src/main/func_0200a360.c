#include "types.h"
typedef struct N { struct N *next; } N;
extern struct { N *f0; u32 f4; N *f8; } data_0211ed80;
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
u32 func_0200a360(void) {
    u32 n;
    u32 s;
    N *p;
    s = func_02008b2c();
    n = 0;
    p = data_0211ed80.f0;
    while (p != 0) {
        p = p->next;
        n++;
    }
    func_02008b40(s);
    return n;
}
