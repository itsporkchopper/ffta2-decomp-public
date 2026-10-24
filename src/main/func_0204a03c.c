#include "types.h"
#pragma opt_propagation off
typedef struct { u32 a, b, c, d; } E;
typedef struct { char c[15]; } S15;
typedef struct { char a, b; } P2;
typedef struct { P2 p[10]; } S20;
extern E data_021298dc[];
extern const char data_0211c23c[], data_0211c24c[], data_0211c258[], data_0211c26c[];
extern const char data_0211c278[], data_0211c288[], data_0211c294[], data_0211c2ac[];
extern void func_02013f5c(char *d, const char *f, u32 a);
extern void func_020140f0(char *d, const char *s);
extern u32 func_0201d65c(void);
extern void func_02006be8(char *d, const char *f, u32 a);
extern u32 func_0201fe38(char *s);
extern void func_0201ff60(u32 a, u32 b, u32 c);
extern u32 func_02086094(u32 a, u32 b);
BOOL func_0204a03c(u32 k, u32 arg, u32 x, u32 idx)
{
    char b[256];
    char a[256];
    E *e = &data_021298dc[idx];
    e->b = x;
    e->c = func_02086094(5, x);
    switch (k) {
    case 1:
        *(S15 *)b = *(S15 *)data_0211c23c;
        func_02013f5c(a, data_0211c24c, arg);
        func_020140f0(b, a);
        break;
    case 2:
        { S20 *q = (S20 *)b; *q = *(S20 *)data_0211c258; }
        func_02013f5c(a, data_0211c26c, arg);
        func_020140f0(b, a);
        break;
    case 3:
    case 5:
        *(S15 *)b = *(S15 *)data_0211c278;
        func_02013f5c(a, data_0211c288, arg);
        func_020140f0(b, a);
        break;
    case 8:
        func_02006be8(b, data_0211c294, func_0201d65c());
        func_02013f5c(a, data_0211c2ac, arg);
        func_020140f0(b, a);
        break;
    case 0: case 4: case 6: case 7:
        break;
    }
    e->d = func_0201fe38(b);
    func_0201ff60(e->d, e->c, e->b);
    return 1;
}
