#include "types.h"
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; u8 pad10[8]; u32 (*f18)(void); } D;
extern D data_021213a0;
extern void func_02010ed4(void);
extern void func_02008e98(void);
void func_02010e78(u32 a, u32 b) {
    u32 r;
    if ((b & 0x3f) == 0x11) {
        if (data_021213a0.fc != 0) return;
        r = 0;
        if (data_021213a0.f18 != 0) {
            r = data_021213a0.f18();
        }
        if (r != 0) {
            func_02010ed4();
        }
        data_021213a0.fc = 1;
    } else {
        func_02008e98();
    }
}
