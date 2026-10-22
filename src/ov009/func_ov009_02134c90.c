#include "types.h"

typedef struct { u8 pad[0xc]; void (*cb)(s32); } C;

typedef struct {
    u8 pad[0x30];
    s32 w30;
} G;

extern G *data_ov009_02134e6c;
extern s8 data_ov009_02134e60;

extern void func_0210ceb4(s32 a);
extern void func_ov009_02133684(C *c);
extern void func_ov009_02134a5c(C *c, s32 *out);
extern void func_02042534(s32 a, s32 b, s32 c);
extern void func_02042460(s32 a, s32 b);
extern void func_0208a55c(s32 a, s32 b, s32 c);
extern s32 func_0208a5bc(void);
extern s32 func_0210ced4(void);
extern u32 func_ov009_021342b4(C *c);
extern u32 func_ov009_02133e14(C *c);
extern u32 func_ov009_0213456c(C *c);
extern void func_0210dd04(C *c, u32 a);
extern void func_ov009_02134c7c(C *c, u32 a);
extern s32 func_0210d460(void);
extern void func_ov009_021339fc(C *c);

s8 func_ov009_02134c90(C *c)
{
    s32 local;
    s32 r;

    func_0210ceb4(0);
    func_ov009_02133684(c);
    func_ov009_02134a5c(c, &local);
    func_02042534(data_ov009_02134e6c->w30, 1, 0x64);
    func_02042460(data_ov009_02134e6c->w30, 0);
    func_0208a55c(0x20, 0x1e, 0);
    for (;;) {
        if (func_0208a5bc() != 0) break;
        c->cb(1);
    }
    switch (local) {
    case 0:
        switch (func_0210ced4()) {
        case 0:
        case 3:
            func_ov009_021342b4(c);
            break;
        case 1:
            func_ov009_02133e14(c);
            break;
        case 2:
            func_ov009_0213456c(c);
            break;
        }
        break;
    case 4:
        func_0210dd04(c, 0x90ab);
        break;
    case 3:
        func_ov009_02134c7c(c, 0xcb8f);
        r = func_0210d460();
        if (r != 0 && r != 2) {
            func_0210dd04(c, r == 0x400 ? 0x90a7 : 0x90ab);
        }
        if (func_0210ced4() == 1) {
            func_ov009_02133e14(c);
        }
        break;
    }
    func_ov009_021339fc(c);
    return data_ov009_02134e60;
}
