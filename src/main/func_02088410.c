#include "types.h"

extern u8 data_0212ee2c[];
extern const char data_0211ca98[];
extern const char data_0211caa4[];
extern const char data_0211cab0[];
extern const char data_0211cabc[];
extern const char data_0211cac8[];
extern const char data_0211cad4[];
extern const char data_0211cae0[];
extern const char data_0211caf0[];
extern const char data_0211cafc[];
extern const char data_0211cb08[];
extern const char data_0211cb14[];
extern void func_02009594(void *p, u32 v, u32 n);
extern void func_020cad6c(s32 a, s32 b);
extern s32 func_0201f568(void);
extern void func_020a41dc(s32 a, const char *s, s32 b, s32 c);

void func_02088410(s32 m)
{
    func_02009594(data_0212ee2c, 0, 0x64);
    if (m == 10) {
        return;
    }
    if (m != 7) {
        func_020cad6c(3, -1);
        func_020cad6c(2, -1);
    }
    if (m == 2) {
        if (func_0201f568() != 3) {
            func_020cad6c(0x15, -1);
        }
    }
    func_020a41dc(0, data_0211ca98, 2, 0);
    if (m != 7) {
        func_020a41dc(0, data_0211caa4, 2, 0);
    }
    if (m == 2) {
        func_020a41dc(0, data_0211cab0, 2, 0);
    }
    func_020a41dc(0, data_0211cabc, 2, 0);
    if (m == 2) {
        func_020a41dc(0, data_0211cac8, 2, 0);
    }
    if (m != 7) {
        func_020a41dc(0, data_0211cad4, 2, 0);
        func_020a41dc(0, data_0211cae0, 2, 0);
    }
    func_020a41dc(0, data_0211caf0, 2, 0);
    if (m != 7) {
        func_020a41dc(0, data_0211cafc, 2, 0);
        func_020a41dc(0, data_0211cb08, 2, 0);
    }
    if (m == 2) {
        if (func_0201f568() != 3) {
            func_020a41dc(0, data_0211cb14, 2, 0);
        }
    }
}
