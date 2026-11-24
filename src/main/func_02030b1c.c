#include "types.h"
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern void func_02030184(void *p);
extern void EfxSequenceResource_ClearTable(void *p);
extern void func_02028e50(void *p);
extern void func_0202f464(void *p);
extern void func_0202bc64(void *p);
extern void func_02036a20(void *p);
extern void EfxSequenceResource_CopyHeader(void *p);
extern void func_02038bd0(void *p);
extern void EfxSequenceResource_CopyCommandHeader(void *p, s32 n);
extern void func_02038c8c(void *p);
extern void EfxSequenceResource_CopyCommandEntry(void *p, s32 n);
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
        MI_CpuCopy8(m->d, b, 0x40);
        func_02030184(b);
        MI_CpuCopy8(b, data_0212896c, 0x40);
        break;
    case 0x500: EfxSequenceResource_ClearTable(m); break;
    case 0x510: func_02028e50(m); break;
    case 0x520: func_0202f464(m); break;
    case 0x530: func_0202bc64(m); break;
    case 0x540:
        MI_CpuCopy8(m->d, t, 4);
        func_02036a20(t);
        break;
    case 0x600: EfxSequenceResource_CopyHeader(m->d); break;
    case 0x601: func_02038bd0(m->d); break;
    case 0x610: EfxSequenceResource_CopyCommandHeader(m->d, len - 0xc); break;
    case 0x611: func_02038c8c(m->d); break;
    case 0x620: EfxSequenceResource_CopyCommandEntry(m->d, len - 8); break;
    case 0x700: func_02028f60(m->d, len - 0xc); break;
    case 0x800: func_0202f578(m->d, len - 0xc); break;
    case 0x900: func_0202f8d8(m->d); break;
    case 0xa00: func_0202bd74(m->d, len - 0xc); break;
    case 0xb00: func_02036784(m->d); break;
    case 0x1000: func_0202836c(m->d); break;
    case 0x5000:
        MI_CpuCopy8(m->d, &a, 1);
        MI_CpuCopy8(m->d + 1, &c, 4);
        MI_CpuCopy8(m->d + 5, &d, 4);
        MI_CpuCopy8(m->d + 9, &e, 4);
        if (a == 0) func_02029cf8(0, (s8)c, (s8)d);
        break;
    }
}
