#include "types.h"

typedef struct {
    u8 pad[0xd];
    u8 b0d;
    u8 pad1[0x3a - 0xe];
    u8 p0 : 4;
    u8 f4 : 1;
    u8 f5 : 1;
    u8 f6 : 1;
    u8 f7 : 1;
    u8 g0 : 1;
} Q;
typedef struct {
    u8 pad[4];
    u16 h4;
    u16 h6;
    u8 pad8[0x18 - 8];
    u16 h18;
    u8 pad1a[3];
    u8 b1d;
    u8 pad1e[6];
    u8 b24[1];
} T;
typedef struct { u8 pad[7]; u8 b7; } K;

extern u8 *Unit_GetProperty(s32 p, s32 k);
extern void BitArray_Set(u8 *o, s32 a, s32 b);
extern K *SystemData_GetUnitFlagRecord(s32 a);

static inline BOOL chk(s32 p, u32 m)
{
    return ((u32)Unit_GetProperty(p, 8) & m) != 0;
}

void Unit_ApplyEventTemplateBattleState(s32 p, Q *q, u32 n)
{
    u8 *o;
    T *t;
    s32 g;

    if (chk(p, 0x40) != 0) {
        return;
    }
    o = Unit_GetProperty(p, 0x27);
    if (q->f4) BitArray_Set(o, 0x1f, 1);
    if (q->f5) BitArray_Set(o, 0xd, 1);
    if (q->f6) BitArray_Set(o, 0x2e, 1);
    if (q->f7) BitArray_Set(o, 0xc, 1);
    if (q->g0) BitArray_Set(o, 0x20, 1);
    t = (T *)Unit_GetProperty(p, 1);
    t->b1d = n + 1;
    t->h18 = q->b0d;
    if (q->f4) t->b24[SystemData_GetUnitFlagRecord(0x1f)->b7] = 1;
    if (q->f6) t->b24[SystemData_GetUnitFlagRecord(0x2e)->b7] = 1;
    if (q->g0) t->b24[SystemData_GetUnitFlagRecord(0x20)->b7] = 1;
    g = 0;
    if (chk(p, 0x20)) {
        if (chk(p, 0x1000)) {
            g = 1;
        }
    }
    if (g != 0) {
        return;
    }
    t->h4 = (u32)Unit_GetProperty(p, 0x1d);
    t->h6 = 0;
}
