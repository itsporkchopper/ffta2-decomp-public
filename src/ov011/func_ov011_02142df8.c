#include "types.h"

typedef struct {
    u16 h0;
} G;

extern G data_ov011_02143ca8;
extern void func_02009594(void *, s32, s32);
extern void func_020210b4(s32);
extern void func_020a0e74(s32);
extern void func_020838e4(s32);
extern void func_02084af8(s32, s32, s32);
extern s32 func_0208ac10(void);
extern void func_02088410(s32);
extern void func_020cad6c(s32, s32);

void func_ov011_02142df8(void) {
    func_02009594(&data_ov011_02143ca8, 0, 0x14c);
    data_ov011_02143ca8.h0 = 1;
    func_020210b4(2);
    func_020a0e74(3);
    func_020838e4(3);
    func_02084af8(5, 0x34, 0);
    if (func_0208ac10() == 5) {
        func_02084af8(5, 0x32, 0);
    }
    func_02088410(3);
    if (func_0208ac10() == 5) {
        func_020cad6c(0xc, -1);
    }
}
