#include "types.h"

typedef struct {
    u32 w0, w1;
    void *p1, *p2;
    void *init, *upd, *fin;
} S;

extern S data_02119420;
extern void func_0200ce4c(void);
extern void func_0200ce9c(void);
extern void func_0200cff0(void);
extern void func_0200d280(u32, u32, u32, u32, u32, S *);

void func_0200d1ec(u32 a, u32 b, u32 c, u32 d, u32 e)
{
    u8 ctx[0x68];
    u8 digest[0x14];
    S s = data_02119420;

    s.p1 = ctx;
    s.p2 = digest;
    s.init = (void *)func_0200ce4c;
    s.upd = (void *)func_0200ce9c;
    s.fin = (void *)func_0200cff0;
    func_0200d280(a, b, c, d, e, &s);
}
