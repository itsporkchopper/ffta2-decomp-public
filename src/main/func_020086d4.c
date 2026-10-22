#include "types.h"
typedef struct { u32 pad[3]; u64 fire; } A;
extern u64 func_02008634(void);
extern void func_020066c4(u32, void *, u32);
extern void func_02006738(u32);
extern void func_020089d0(void);
void func_020086d4(A *a) {
    s64 d;
    u16 v;
    u64 now = func_02008634();
    *(vu16 *)0x04000106 = 0;
    d = a->fire - now;
    func_020066c4(1, func_020089d0, 0);
    if (d < 0) {
        v = 0xfffe;
    } else if (d < 0x10000) {
        v = ~d;
    } else {
        v = 0;
    }
    *(vu16 *)0x04000104 = v;
    *(vu16 *)0x04000106 = 0xc1;
    func_02006738(0x10);
}
