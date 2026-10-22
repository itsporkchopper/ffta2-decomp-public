#include "types.h"

typedef struct { s32 k; s32 f4; s32 f8; s32 fc; void *f10; void *f14; } A;
typedef struct { s32 z; u32 v; A *a; } B;

extern void func_ov012_02133b28(void);
extern void func_ov012_02133c30(void);
extern void func_ov012_02133e14(void);
extern void func_ov012_02133f0c(void);
extern void func_02009594(void *, u32, u32);
extern u32 func_020b1cfc(s32, s32, void *, void *);
extern void func_020b25c8(u32);

void func_ov012_021332dc(u32 *self) {
    B b;
    A a;
    func_02009594(&a, 0, 0x18);
    b.z = 0;
    b.v = self[0];
    b.a = &a;
    a.f14 = self;
    a.k = 1;
    a.f4 = 0;
    a.f8 = -1;
    self[1] = func_020b1cfc(0, 0x88, func_ov012_02133b28, &b);
    a.k = 2;
    a.f8 = -1;
    self[2] = func_020b1cfc(0, 0x88, func_ov012_02133c30, &b);
    a.k = 3;
    a.f4 = 0;
    a.f8 = -1;
    self[3] = func_020b1cfc(0, 0x88, func_ov012_02133b28, &b);
    a.k = 4;
    a.fc = 0;
    a.f10 = func_ov012_02133e14;
    a.f4 = -1;
    a.f8 = -1;
    self[4] = func_020b1cfc(0, 0x1c8, func_ov012_02133f0c, &b);
    a.k = 6;
    a.f4 = 0;
    a.f8 = 0xc;
    self[6] = func_020b1cfc(0, 0x88, func_ov012_02133b28, &b);
    func_020b25c8(self[1]);
    func_020b25c8(self[2]);
    func_020b25c8(self[3]);
    func_020b25c8(self[4]);
}
