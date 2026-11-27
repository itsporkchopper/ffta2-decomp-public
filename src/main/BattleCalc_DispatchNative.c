#include "types.h"
typedef struct { u32 f0, f4, f8; u8 pad[0x1c]; u32 f28 : 4; } R;
typedef struct {
    u8 pad[0x3c]; R *f3c; s16 f40; u16 f42; u16 f44; u8 pad2; s8 f47;
    u8 pad3[0x18]; u32 arr[8]; u32 f80; u32 f84;
} Q;
typedef struct { u8 pad[0x208]; u32 f208; u8 pad2[0xc4]; Q *q; } S;
extern u8 *Battle_GetContext(void);
extern u32 Battle_NextRandomU16(void);
extern s32 ScriptBuiltin_DispatchGameDataOperations(void);
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleCalcSetNativeStateArgumentFormat[], gBattleCalcGetNativeStateArgumentFormat[];
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
s32 BattleCalc_DispatchNative(S *self, s32 msg)
{
    Q *q = self->q;
    s32 a11, b11, c11, d11, ev11;
    s32 a12, b12, c12, d12;
    switch (msg) {
    case 4:
        self->f208 = Battle_NextRandomU16();
        return 2;
    case 0x11:
        ScriptVm_ReadArguments(self, gBattleCalcSetNativeStateArgumentFormat, &a11, &b11, &c11, &d11, &ev11);
        switch (a11) {
        case 0:
            if (c11 >= 0 && (u32)c11 < 8) q->arr[c11] = ev11;
            break;
        case 4:
            q->f84 = ev11;
            break;
        }
        return 2;
    case 0x12:
        ScriptVm_ReadArguments(self, gBattleCalcGetNativeStateArgumentFormat, &a12, &b12, &c12, &d12);
        switch (a12) {
        case 0:
            if (c12 >= 0 && (u32)c12 < 8) self->f208 = q->arr[c12];
            else self->f208 = 0;
            break;
        case 1:
            self->f208 = q->f47;
            break;
        case 2: {
            s32 t = q->f47;
            if (t <= 0) {
                self->f208 = 1;
            } else {
                s32 one = 1;
                s32 v = one;
                if ((q->f42 & (one << (t - 1))) == 0) v = 0;
                self->f208 = (s8)v;
            }
            break;
        }
        case 3: {
            s32 i = 0;
            s32 p;
            self->f208 = 0;
            goto cond;
        body: {
                R *r = (R *)((u8 *)q->f3c + i * 0x2c);
                if (r->f28 == c12) {
                    switch (b12) {
                    case 1: self->f208 = r->f0; break;
                    case 2: self->f208 = r->f4; break;
                    case 3: self->f208 = r->f8; break;
                    }
                    break;
                }
            }
            i++;
        cond:
            if (i <= ((volatile Q *)q)->f40) goto body;
            p = 0;
            goto fin;
        }
        fin:
            break;
        case 4:
            self->f208 = q->f80;
            break;
        case 5:
            if (b12 == 0) {
                self->f208 = q->f44 & (1 << c12);
            } else {
                self->f208 = (*(u32 *)(Battle_GetContext() + 0xc930) & 0x20000000) != 0;
            }
            break;
        }
        return 2;
    default:
        return ScriptBuiltin_DispatchGameDataOperations();
    }
}
