#include "types.h"

typedef struct N {
    struct N *next;
    u8 pad[0xc];
    s32 f10;
    s32 f14;
    u32 f18;
    u32 f1c;
    u32 f20;
    u16 h24;
} N;
typedef struct { u8 pad[4]; u8 b4; u8 b5; } A;

extern s32 Battle_FindAiActionCandidateIndexByKey(A *, s32);
extern N *Battle_GetAiActionCandidateByIndex(A *, s32);
extern s32 Battle_FindNextAiActionCandidateForUnit(A *, s32, s32);
extern s32 Battle_SelectAiAbilityTargetPositionAndMarkFailure(A *, u32, s32, s32, s32, s32, u8 *, u8 *, u8 *);

#pragma opt_propagation off
s32 Battle_SelectAiActionForTargetUnit(A *a, s32 b, s32 c, u32 *d, s32 pe, u8 *f, s32 pg, s32 ph)
{
    u8 l[4];
    s32 lh;
    s32 idx;
    s32 r;
    s32 le;
    s32 lg;
    N *n;
    u8 t2;
    u8 t3;
    u32 fl;
    u32 f7;
    l[3] = 0xff;
    l[2] = 0xff;
    l[0] = a->b4;
    l[1] = a->b5;
    idx = Battle_FindAiActionCandidateIndexByKey(a, b);
    lh = ph;
    lg = pg;
    le = pe;
    goto cond;
body:
    n = Battle_GetAiActionCandidateByIndex(a, idx);
    if (n->f14 <= 0) goto after;
    if ((n->f20 & 0x108) != 0) goto next;
    fl = n->f18;
    f7 = fl & 7;
    if (lg != 0) {
        if (f7 == 1) goto next;
        if (lh == 0) {
            if (f7 != 2) goto next;
            if ((fl & 0x100) == 0) goto next;
        } else {
            if ((fl & 0x40) != 0) goto next;
            if ((fl & 0x10) != 0) goto next;
            if ((fl & 0x400) != 0) goto next;
        }
    } else {
        if (f7 == 2) goto next;
        if (lh == 0) {
            if (f7 == 1 && (fl & 0x100) == 0) goto next;
        } else {
            if ((fl & 0x80) != 0) goto next;
        }
    }
    r = Battle_SelectAiAbilityTargetPositionAndMarkFailure(a, n->h24, b, 6, c, le, f, &l[0], &l[2]);
    if (r < -1) return 0;
    if (r != -1 && r != 0) {
        *d = n->h24;
        return r;
    }
next:
    idx = Battle_FindNextAiActionCandidateForUnit(a, idx, b);
cond:
    if (idx >= 0) goto body;
after:
    t2 = l[2];
    if (t2 == 0xff || f == 0) return 0;
    t3 = l[3];
    f[0] = t2;
    f[1] = t3;
    return 3;
}
