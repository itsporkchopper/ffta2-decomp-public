#include "types.h"
typedef struct { u8 pad[0xc]; void (*f)(u32 a); } O;
extern const char data_0211e734[];
extern u32 func_0201d65c(void);
extern void func_02006be8(char *buf, const char *fmt, u32 n);
extern u32 func_0201fe38(char *name);
extern u32 func_0201fea0(void);
extern u8 *func_02086094(u32 a, u32 n);
extern void func_0201ff60(u32 a, u8 *b, u32 c);
extern s32 func_02020000(u32 h);
extern void func_02009650(void *src, void *dst, u32 n);
extern void func_0208610c(u8 *p);
extern void func_0201ffe8(u32 h);
#pragma opt_propagation off
void func_02102e30(O *o, u32 sel, void *dst)
{
    u32 h4[4];
    char name[0x40];
    u32 h, n;
    u8 *buf;
    u8 *src;
    s32 i;
    u32 off;
    func_02006be8(name, data_0211e734, func_0201d65c());
    h = func_0201fe38(name);
    n = func_0201fea0();
    buf = func_02086094(5, n);
    func_0201ff60(h, buf, n);
    goto wc;
wb:
    o->f(1);
wc:
    if (func_02020000(h) == 0) goto wb;
    i = 0;
    goto cc;
cb:
    h4[i] = ((u32 *)buf)[i];
    i++;
cc:
    if (i < 4) goto cb;
    off = 0x10;
    switch (sel) {
    case 0:
        src = buf + 0x10;
        break;
    case 1:
        src = buf + (off + h4[0]);
        break;
    case 2:
        src = buf + (off + (h4[0] + h4[1]));
        break;
    case 3:
        src = buf + (off + (h4[2] + (h4[0] + h4[1])));
        break;
    }
    func_02009650(src, dst, h4[sel]);
    func_0208610c(buf);
    func_0201ffe8(h);
}
