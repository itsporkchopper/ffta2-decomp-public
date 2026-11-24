#pragma opt_strength_reduction off
#pragma opt_propagation off
#include "types.h"

typedef struct {
    u32 a, b;
} E;
extern u8 data_021276f8;
extern const u8 data_0211be1c[];
extern const u8 data_0211be2c[];
extern const u8 data_0211be3c[];
extern const u8 data_0211be54[];
extern const u8 data_0211be6c[];
extern E *data_02126e30;
extern E *data_02126e2c;
extern struct {
    u32 pad;
    u32 f4;
} data_02126194;
extern u8 data_0212619c[];
extern u8 data_0212622c[];
extern u8 data_02127704[];
extern u32 data_021276f4;

extern s32 func_0201f7e4(const u8 *p);
extern E *Mem_AllocFromHeap(u32 a, s32 b, u32 c, s32 d);
extern void func_0201f814(const u8 *p, E *e, s32 n);
extern void func_0200c428(u8 *p, const u8 *q);

void func_0201f6a8(void)
{
    s32 n;
    s32 i;
    s32 f;
    s32 m;
    data_021276f8 = 0;
    n = func_0201f7e4(data_0211be1c);
    m = n;
    f = n < 0 ? 0 : (m = n, 1);
    if (m < 0) m = -m;
    data_02126e30 = Mem_AllocFromHeap(0, m, 1, f);
    func_0201f814(data_0211be2c, data_02126e30, n);
    n = func_0201f7e4(data_0211be3c);
    m = n;
    f = n < 0 ? 0 : (m = n, 1);
    if (m < 0) m = -m;
    data_02126e2c = Mem_AllocFromHeap(0, m, 1, f);
    func_0201f814(data_0211be54, data_02126e2c, n);
    data_02126194.f4 = data_02126e30->a;
    func_0200c428(data_0212619c, data_0211be6c);
    i = 0;
    goto c1;
b1:
    data_0212622c[i * 0x20] = 0;
    i++;
c1:
    if (i < 0x60) goto b1;
    i = 0;
    goto c2;
b2:
    data_02127704[i] = 0xff;
    i++;
c2:
    if (i < 0x60) goto b2;
    data_021276f4 = 0;
}
