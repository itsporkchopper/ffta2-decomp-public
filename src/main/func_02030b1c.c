#include "types.h"
extern void func_02009650(void *src, void *dst, u32 n);
extern void func_02030184(void *p);
extern void func_020388bc(void *p);
extern void func_02028e50(void *p);
extern void func_0202f464(void *p);
extern void func_0202bc64(void *p);
extern void func_02036a20(void *p);
extern void func_02038b30(void *p);
extern void func_02038bd0(void *p);
extern void func_02038be8(void *p, s32 n);
extern void func_02038c8c(void *p);
extern void func_02038ca8(void *p, s32 n);
extern void func_02028f60(void *p, s32 n);
extern void func_0202f578(void *p, s32 n);
extern void func_0202f8d8(void *p);
extern void func_0202bd74(void *p, s32 n);
extern void func_02036784(void *p);
extern void func_0202836c(void *p);
extern void func_02029cf8(s32 a, s32 b, s32 c);
extern u8 data_0212896c[];
typedef struct { u16 id; u16 cmd; u32 v; u8 d[4]; } M;
void func_02030b1c(M *m, s32 len)
{
    u8 a;
    u8 b[0x40];
    u32 e, d, c;
    u16 t[2];
    switch (m->cmd) {
    case 0x401:
        func_02009650(m->d, b, 0x40);
        func_02030184(b);
        func_02009650(b, data_0212896c, 0x40);
        break;
    case 0x500: func_020388bc(m); break;
    case 0x510: func_02028e50(m); break;
    case 0x520: func_0202f464(m); break;
    case 0x530: func_0202bc64(m); break;
    case 0x540:
        func_02009650(m->d, t, 4);
        func_02036a20(t);
        break;
    case 0x600: func_02038b30(m->d); break;
    case 0x601: func_02038bd0(m->d); break;
    case 0x610: func_02038be8(m->d, len - 0xc); break;
    case 0x611: func_02038c8c(m->d); break;
    case 0x620: func_02038ca8(m->d, len - 8); break;
    case 0x700: func_02028f60(m->d, len - 0xc); break;
    case 0x800: func_0202f578(m->d, len - 0xc); break;
    case 0x900: func_0202f8d8(m->d); break;
    case 0xa00: func_0202bd74(m->d, len - 0xc); break;
    case 0xb00: func_02036784(m->d); break;
    case 0x1000: func_0202836c(m->d); break;
    case 0x5000:
        func_02009650(m->d, &a, 1);
        func_02009650(m->d + 1, &c, 4);
        func_02009650(m->d + 5, &d, 4);
        func_02009650(m->d + 9, &e, 4);
        if (a == 0) func_02029cf8(0, (s8)c, (s8)d);
        break;
    }
}
