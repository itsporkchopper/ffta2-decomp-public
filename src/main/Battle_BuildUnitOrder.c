#include "types.h"

#pragma opt_lifetimes off

typedef struct O {
    u32 id;
    s16 h4;
    u8 b6, b7, b8, b9, ba;
    u8 pad[1];
} O;

extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 Battle_BuildUnitOrderRecords(O *o, s32 a, s32 b, s32 c);
extern void Battle_AdvanceUnitOrderUntilReady(O *o, s32 n, s32 f);
extern void Battle_ConsumeUnitOrderReadiness(O *o, s32 c);
extern void Unit_SetFlagCounter(u32 id, s32 a, s32 b);
extern void Battle_ClearUnitReadiness(u32 id);

void Battle_BuildUnitOrder(s32 *out, s32 iters, s32 nout, s32 flag, s32 p5, s32 p6, s32 p7)
{
    O buf[18];
    s32 n, c, i, a;

    MI_CpuFill8(buf, 0, 0xd8);
    n = Battle_BuildUnitOrderRecords(buf, 1, p5, p6);
    if (n == 0) {
        MI_CpuFill8(out, 0, nout * 4);
        return;
    }
    a = flag;
    c = p7;
    i = 0;
    goto cond1;
body1:
    Battle_AdvanceUnitOrderUntilReady(buf, n, a);
    Battle_ConsumeUnitOrderReadiness(buf, c);
    c = 0x32;
    a = 0;
    i++;
cond1:
    if (i < iters) goto body1;
    i = 0;
    goto cond2;
body2:
    if (iters < 0) {
        out[i] = 0;
        goto inci;
    }
    Battle_AdvanceUnitOrderUntilReady(buf, n, a);
    Battle_ConsumeUnitOrderReadiness(buf, c);
    a = 0;
    if (buf[0].b8 != 0) {
        buf[0].b8--;
        if (flag != 0) Unit_SetFlagCounter(buf[0].id, 0x18, buf[0].b8);
    }
    if (buf[0].b8 != 0) {
        buf[0].h4 = 0;
        if (flag != 0) Battle_ClearUnitReadiness(buf[0].id);
    } else {
        c = 0x32;
        out[i] = buf[0].id;
inci:
        i++;
    }
    iters++;
cond2:
    if (i < nout) goto body2;
}
