#include "types.h"
extern u8 data_0212f014[];
extern void func_0209fbb0(void *p);
extern s32 func_0208f200(void);
extern void func_0209fbfc(void *p);
extern void func_0209fcd8(void *p);
void func_020a0534(u8 *self) {
    switch (*(s32 *)(self + 8)) {
    case 0:
        func_0209fbb0(data_0212f014);
        *(s32 *)(self + 8) = 1;
        break;
    case 1:
        if (func_0208f200() == 0) return;
        func_0209fbfc(data_0212f014);
        *(s32 *)(self + 8) = 2;
        break;
    case 2:
        func_0209fcd8(data_0212f014);
        break;
    }
}
