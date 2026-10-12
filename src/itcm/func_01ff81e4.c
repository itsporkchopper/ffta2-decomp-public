#include "types.h"

extern vu16 data_0211ed2c;
extern void func_01ff8300(void);
extern void func_01ff8218(void);

void func_01ff81e4(void) {
    while (data_0211ed2c == 0) {
    }
    *(vu16 *)0x4000208 = 0;
    func_01ff8300();
    func_01ff8218();
}
