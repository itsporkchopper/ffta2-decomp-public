#include "types.h"

typedef struct { u16 f0; u16 f2; u32 f4; u32 f8; u32 fc; u32 f10; u8 f14[0x1c]; u8 f30[0x10]; } T;
typedef struct { u8 p0[4]; u8 *f4; } S;

extern S *func_ov013_021361bc(void);
extern s32 func_ov013_02136230(s32 a, s32 b, s32 c);
extern void func_02007b44(void *p, u32 n);
extern s32 func_ov013_021368bc(void);
extern s32 func_ov013_02136850(void);
extern void func_ov013_02136030(s32 a, s32 b);
extern void func_02009414(s32 v, void *dst, u32 n);
extern void func_02009430(void *src, void *dst, u32 n);
extern s32 func_ov013_0213614c(T *t, s32 n);

s32 func_ov013_02137154(s32 a, u32 b, s32 c, u32 d, u16 e, void *f)
{
    T t;
    u8 *s;
    s32 r;

    s = func_ov013_021361bc()->f4;
    r = func_ov013_02136230(2, 7, 8);
    if (r != 0) {
        return r;
    }
    func_02007b44(s + 0x188, 2);
    func_02007b44(s + 0xc6, 2);
    if (*(u16 *)(s + 0x188) != 0 && *(u16 *)(s + 0xc6) != 1) {
        return 3;
    }
    func_02007b44(s + 0xc, 4);
    if (*(u32 *)(s + 0xc) == 1) {
        return 3;
    }
    if (c & 0x3f) {
        return 6;
    }
    if (e & 0x1f) {
        return 6;
    }
    func_02007b44(s + 0x9c, 2);
    if (*(u16 *)(s + 0x9c) == 0) {
        if (c < func_ov013_021368bc()) {
            return 6;
        }
        if (e < func_ov013_02136850()) {
            return 6;
        }
    }
    func_ov013_02136030(0xe, a);
    func_02009414(0, &t, 0x40);
    t.f0 = 0xe;
    t.f4 = b;
    t.f8 = (u32)c >> 1;
    t.fc = d;
    t.f10 = e;
    func_02009414(0, t.f14, 0x1c);
    func_02009430(f, t.f30, 0x10);
    r = func_ov013_0213614c(&t, 0x40);
    if (r == 0) {
        r = 2;
    }
    return r;
}
