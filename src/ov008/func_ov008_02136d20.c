#include "types.h"

typedef struct {
    u8 pad[4];
    u8 f4[0x198];
    u8 f19c;
    u8 f19d;
    u8 f19e;
    u8 pad1;
    u8 f1a0[8];
    u8 f1a8[8];
} P;
typedef struct { u32 a; P *p; } G;
typedef struct {
    u8 pad[0x80];
    u32 f80;
    u8 pad1[4];
    u8 *f88;
} O;
extern G data_ov008_02139b40;
extern u32 func_ov008_02136c9c(void *out, s32 sel);
extern void func_0210aca0(void *a, u32 b);
extern void func_020b37c4(u8 *o, s32 a, u32 b, u32 c);
extern void func_020b3be0(u8 *o, u32 a, u32 b, u32 c);
extern void func_ov008_02136230(u32 a);

void func_ov008_02136d20(O *o, s32 sel)
{
    u32 v;
    data_ov008_02139b40.p->f19e = sel;
    data_ov008_02139b40.p->f19c = func_ov008_02136c9c(data_ov008_02139b40.p->f4, sel);
    func_0210aca0(data_ov008_02139b40.p->f4, data_ov008_02139b40.p->f19c);
    data_ov008_02139b40.p->f19d = data_ov008_02139b40.p->f1a0[sel];
    if (data_ov008_02139b40.p->f19d >= data_ov008_02139b40.p->f19c) {
        data_ov008_02139b40.p->f19d = data_ov008_02139b40.p->f19c - 1;
        data_ov008_02139b40.p->f1a0[sel] = data_ov008_02139b40.p->f19d;
    }
    v = data_ov008_02139b40.p->f1a8[sel];
    func_020b37c4(o->f88, *(s16 *)(o->f88 + 0x9e), data_ov008_02139b40.p->f19c, 0);
    func_020b3be0(o->f88, v, data_ov008_02139b40.p->f19d, 0);
    func_ov008_02136230(o->f80);
}
