#include "types.h"
extern void MIi_CpuCopy16(void *, void *, u32);
typedef struct {
    u8 pad0[2];
    u8 f2 : 4;
    u8 f2h : 4;
    u8 f3;
    u8 f4;
    u8 pad5[0x15];
    u8 f1a;
    u8 pad1b[0x35];
    u8 f50;
    u8 pad51[0x13];
    u16 f64 : 3;
} S;
typedef struct {
    u8 a, b, c, d;
    u8 pad4[0x16];
    u16 f1a;
} D;
void OS_GetOwnerInfo(u8 *dst) {
    S *src = (S *)0x027ffc80;
    dst[0] = src->f64;
    dst[1] = src->f2;
    dst[2] = src->f3;
    dst[3] = src->f4;
    *(u16 *)(dst + 0x1a) = src->f1a;
    *(u16 *)(dst + 0x52) = src->f50;
    MIi_CpuCopy16((u8 *)src + 6, dst + 4, 0x14);
    MIi_CpuCopy16((u8 *)src + 0x1c, dst + 0x1c, 0x34);
    *(u16 *)(dst + 0x18) = 0;
    *(u16 *)(dst + 0x50) = 0;
}
