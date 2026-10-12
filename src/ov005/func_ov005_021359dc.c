#include "types.h"

typedef struct { u8 pad[0xc]; void (*cb)(s32); } C;

extern u8 *data_ov005_02138dc0;
extern u32 *data_0212f280;
extern void func_020b26d8(void);
extern s32 func_020b204c(void *);
extern u8 *func_020e89a0(void);
extern s32 func_ov005_021335f8(void);
extern void func_020e0f6c(void);
extern void func_0201ddf8(void *, s32);
extern void func_02102a44(s32, s32);
extern void func_02102d24(void);
extern void func_ov005_02134778(s32);
extern void func_02102954(void *, s32);
extern void func_ov005_0213343c(s32);
extern void func_ov005_021334c4(s32);
extern void func_ov005_021334a0(s32);
extern void func_02099e94(void);
extern void func_020a2d04(void);
extern void func_021013f4(void);
extern void func_020ebd50(s32);
extern void func_020a3924(void *);
extern void func_0201f188(void *);

void func_ov005_021359dc(C *c, s32 a, s32 b)
{
    void *h;
    if (*(void **)(data_ov005_02138dc0 + 0x44) != 0) {
        func_020b26d8();
        h = *(void **)(data_ov005_02138dc0 + 0x44);
        w1:
        if (func_020b204c(h) == 0) {
            c->cb(1);
            goto w1;
        }
        *(void **)(data_ov005_02138dc0 + 0x44) = 0;
    }
    if (*(void **)(data_ov005_02138dc0 + 0x3c) != 0) {
        func_020b26d8();
        h = *(void **)(data_ov005_02138dc0 + 0x3c);
        w2:
        if (func_020b204c(h) == 0) {
            c->cb(1);
            goto w2;
        }
        *(void **)(data_ov005_02138dc0 + 0x3c) = 0;
    }
    func_020e89a0();
    if (func_ov005_021335f8() != 0 && *(void **)(data_ov005_02138dc0 + 0x40) != 0) {
        func_020b26d8();
        h = *(void **)(data_ov005_02138dc0 + 0x40);
        w3:
        if (func_020b204c(h) == 0) {
            c->cb(1);
            goto w3;
        }
        *(void **)(data_ov005_02138dc0 + 0x40) = 0;
    }
    func_020e0f6c();
    w4:
        if (func_020b204c(0) == 0) {
            c->cb(1);
            goto w4;
        }
    func_0201ddf8(c, 0);
    func_02102a44(0, -1);
    func_02102d24();
    if (a == 1) func_ov005_02134778(1);
    func_02102954(data_ov005_02138dc0 + 0x160, 1);
    func_ov005_0213343c(a);
    func_ov005_021334c4(a);
    func_ov005_021334a0(a);
    func_02099e94();
    if (*(s32 *)(data_ov005_02138dc0 + 0x3fc) != 0) func_020a2d04();
    if (b == 0) {
        func_021013f4();
    } else if (b == 1) {
        func_020ebd50(1);
    }
    func_020a3924(*(void **)(data_ov005_02138dc0 + 0x38));
    func_020a3924(data_0212f280);
    {
        void *p = data_ov005_02138dc0;
        data_0212f280 = 0;
        func_0201f188(p);
    }
    data_ov005_02138dc0 = 0;
}
