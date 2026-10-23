#include "types.h"

typedef struct {
    u32 pad[3];
    void (*cb)(s32);
} Cb;

extern void *data_02131cf0;
extern const char data_0211e6fc[];
extern void func_0201f188(void *);
extern s32 func_0201d65c(void);
extern void func_02006be8(char *, const char *, s32);
extern s32 func_0201fe38(char *);
extern s32 func_0201fea0(s32);
extern void *func_0201f134(s32, s32, s32, s32);
extern void func_0201ff60(s32, void *, s32);
extern s32 func_02020000(s32);
extern void func_0201ffe8(s32);

void func_02101108(Cb *p)
{
    char buf[0x40];
    s32 a;
    s32 b;
    if (data_02131cf0 != 0) {
        func_0201f188(data_02131cf0);
    }
    func_02006be8(buf, data_0211e6fc, func_0201d65c());
    a = func_0201fe38(buf);
    b = func_0201fea0(a);
    data_02131cf0 = func_0201f134(0, b, 6, 0);
    func_0201ff60(a, data_02131cf0, b);
    goto cond;
body:
    p->cb(1);
cond:
    if (func_02020000(a) == 0) goto body;
    func_0201ffe8(a);
}
