#include "types.h"
typedef struct N { struct N *next; u32 f[5]; } N;
extern struct { N *f0; u32 f4; N *f8; N *fc; N *f10; u32 f14; u32 f18; u32 f1c; u32 f20; } data_0211ed80;
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
void func_0200a084(N *n) {
    u32 s = func_02008b2c();
    if (data_0211ed80.fc == 0) {
        data_0211ed80.f8 = n;
    } else {
        data_0211ed80.fc->next = n;
    }
    data_0211ed80.fc = n;
    n->next = 0;
    func_02008b40(s);
}
