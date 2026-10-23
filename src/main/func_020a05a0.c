#include "types.h"
extern u8 data_0212f014[];
extern const s8 data_0211a904[];
extern void func_0208a5f0(s16 *a, s16 *b, s16 *c, u32 tx, u32 ty);
extern void func_020a0a68(void *p);
void func_020a05a0(u8 *self) {
    s16 a, b, c;
    s32 v[3];
    if (self[4] == 0) return;
    if (self[3] != 0) return;
    if (self[0] == 0 || self[0] == 3) return;
    func_0208a5f0(&a, &b, &c, self[6], self[8]);
    b = b - (data_0211a904[self[1] >> 1] + 0x28);
    v[0] = a;
    v[1] = b;
    v[2] = c;
    func_020a0a68(v);
}
