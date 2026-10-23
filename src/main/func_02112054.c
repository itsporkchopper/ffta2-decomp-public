#include "types.h"

extern struct { u8 f0, f1; u8 pad_a[2]; u16 h4; u8 pad_b[2]; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; u32 f24; u32 f28; u32 f2c; u32 f30; u32 f34; u32 f38; u32 f3c; } data_02132634;
typedef struct { u8 pad[0xc]; void (*cb)(s32); } S;
extern void func_0210e494();
extern void func_0210e4cc(s32 a, S *s);
extern void func_0210ecf4(void);
extern void func_02111a50(void);
extern void func_02111ad4(void);

void func_02112054(S *s)
{
    data_02132634.f8 = 2;
    func_0210e494();
    data_02132634.f20 = 1;
    func_0210e4cc(1, s);
    goto cond;
body:
    func_0210ecf4();
    if (data_02132634.f38 != 0) {
        data_02132634.f38 = 0;
        func_02111a50();
        func_02111ad4();
    } else if (data_02132634.f34 != 0) {
        data_02132634.f34 = 0;
        func_02111ad4();
    }
    s->cb(1);
cond:
    if (data_02132634.f2c == 0) goto body;
    data_02132634.f20 = 0;
}
