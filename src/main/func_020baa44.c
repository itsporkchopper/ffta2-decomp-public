#include "types.h"
#pragma opt_propagation off

typedef struct {
    void *f0;
    u8 f4;
    u8 p5[3];
    u8 f8;
    u8 p9;
    u16 fa;
    u8 pc[0x28 - 0xc];
    u8 f28[12];
    u16 f34;
    u16 f36;
    u16 f38;
} A;

typedef struct {
    u32 pad : 9;
    s32 f : 1;
} W;

extern u32 Unit_GetProperty(void *u, u32 n);
extern s32 Unit_TestFlagSafe(void *u, u32 n);
extern W *func_020bca7c(void);
extern void Battle_RemoveUnitPointer(A *a);
extern void func_02061ec0(A *a);
extern void func_02098030(A *a);
extern void BattleSlot_ClearRecord(void *t);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern s32 func_0209177c(void);
extern void Unit_ClearRecord(A *a);

static inline BOOL nzb(u32 v)
{
    return v != 0;
}

static inline BOOL tm(void *u, u32 m)
{
    return (Unit_GetProperty(u, 8) & m) != 0;
}

void func_020baa44(A *a)
{
    void *t;
    u32 sv;
    u32 x;
    u32 r6;
    u32 r7;

    if (a == 0) return;
    t = (void *)Unit_GetProperty(a, 1);
    if (func_020bca7c()->f) {
        Battle_RemoveUnitPointer(a);
        return;
    }
    func_02061ec0(a);
    x = 0;
    if (tm(a, 0x20)) {
        if (tm(a, 0x1000)) x = 1;
    }
    if (x) func_02098030(a);
    if (t != 0) {
        BattleSlot_ClearRecord(t);
        a->f0 = 0;
    }
    sv = a->f4;
    r6 = 0;
    a->f4 = 0;
    a->f8 = 0;
    a->fa &= ~0x508;
    r7 = r6;
    if (!tm(a, 1)) {
        if (!tm(a, 4)) r7 = 1;
    }
    if (r7) {
        if (!tm(a, 0x20)) r6 = 1;
    }
    if (r6) {
        if (!tm(a, 0x10)) {
            if (func_0209177c() == 2) a->fa &= ~0x800;
            if (tm(a, 0x800)) {
                r7 = r6 = 1;
                if (!Unit_TestFlagSafe(a, 1)) {
                    if (!Unit_TestFlagSafe(a, 9)) r7 = 0;
                }
                if (!r7) {
                    if (!Unit_TestFlagSafe(a, 0xb)) r6 = 0;
                }
                if (nzb(r6)) a->f34 = 1;
                a->f4 = sv;
            } else {
                a->f34 = a->f36;
                a->f38 = 0;
            }
            MI_CpuFill8(a->f28, 0, 12);
        }
    }
    Battle_RemoveUnitPointer(a);
    if (tm(a, 0x10) || tm(a, 0x40)) Unit_ClearRecord(a);
}
