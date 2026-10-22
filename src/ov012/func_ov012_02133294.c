#include "types.h"

extern u32 *data_ov012_021375c0;
extern void func_020a3924(u32);
extern void func_0201f188(void *);

void func_ov012_02133294(void) {
    u32 *p = data_ov012_021375c0;
    if (p == 0) return;
    if (p[0] != 0) {
        func_020a3924(p[0]);
        p[0] = 0;
    }
    func_0201f188(p);
    data_ov012_021375c0 = 0;
}
