#include "types.h"

typedef struct {
    u32 f0;
    u16 h4;
    u16 pad6;
    u32 f8;
    u32 fc;
    u8 b10;
    u8 pad11[3];
    u32 f14 : 1;
} Req;

extern u8 *data_ov005_02138dc0;
extern u8 *func_020e89a0(void);
extern void *func_020b1cfc(u32, u32, void *, u32);
extern s32 func_ov005_021335f8(void);
extern void func_02009594(void *, u32, u32);
extern void func_02084e74(u16, void *);
extern void func_02054034(void *, void *);
extern s32 func_ov005_0213430c(void);
extern s32 func_ov005_021341ac(void);
extern s32 func_ov005_021343f4(void);

void func_ov005_021344ec(s32 unused, s32 a, s32 b)
{
    u8 buf[0x10];
    Req r;

    func_020e89a0();
    if (*(u32 *)(data_ov005_02138dc0 + 0x3c) == 0) {
        *(void **)(data_ov005_02138dc0 + 0x3c) = func_020b1cfc(0, 0x7c, func_ov005_0213430c, 0);
    }
    if (func_ov005_021335f8() != 0) {
        *(void **)(data_ov005_02138dc0 + 0x40) = func_020b1cfc(0, 0x7c, func_ov005_021341ac, 0);
    }
    if (*(u32 *)(data_ov005_02138dc0 + 0x44) == 0) {
        *(void **)(data_ov005_02138dc0 + 0x44) = func_020b1cfc(0, 0x7c, func_ov005_021343f4, 0);
    }
    func_02009594(&r, 0, 0x18);
    r.h4 = 0x12;
    r.f0 = 1;
    r.fc = 0;
    r.f8 = 1;
    r.f14 = 1;
    r.fc = b ? 1 : 0;
    r.b10 = 0xf8;
    func_02084e74(a, buf);
    func_02054034(&r, buf);
}
