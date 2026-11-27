#include "types.h"
#pragma opt_propagation off
typedef struct { u8 pad[4]; s16 h4; } L;
typedef struct { u8 pad[0x20]; u32 f20; } R;
extern L *Battle_GetCurrentAiActionList(u8 *s);
extern s32 Battle_ReadAiActionCandidate(u8 *s, s32 i, u32 *id, u16 *h);
extern R *AbilityData_GetRecord(u32 h);
extern s32 Battle_FindReachableSortedGridDestination(u8 *s, s32 a, s32 b, u8 *c);
extern s32 Battle_SelectAiAbilityTargetPositionAndMarkFailure(u8 *s, s32 a, s32 b, s32 c, s32 d, u8 *e, u8 *f, u8 *g, u8 *h);
s32 Battle_SelectAiActionAbilityAndPosition(u8 *self, s32 a, s32 b, s32 c, u16 *out, u8 *e, u8 *f)
{
    struct { u8 pr[4]; u16 h; u32 id; } w;
    u8 *e2;
    s32 i;
    L *l;
    s32 j;
    s32 r;
    R *x;
    u8 *f2 = f;
    u32 ff;
    w.pr[0] = self[4];
    w.pr[1] = self[5];
    ff = 0xff;
    w.pr[3] = ff;
    w.pr[2] = ff;
    l = Battle_GetCurrentAiActionList(self);
    j = i = 0;
    e2 = e;
    goto cd;
bd:
    if (Battle_ReadAiActionCandidate(self, i, &w.id, &w.h) <= 0) goto nx;
    x = AbilityData_GetRecord(w.h);
    if (w.id == *(u32 *)self) {
        if (((x->f20 << 30) >> 31) == 0) goto nx;
    }
    if (j >= c) {
        if (w.pr[2] != 0xff) goto end;
        if ((*(u32 *)(self + 0x11008) & 2) == 0) goto end;
        if (f2 != 0) {
            if (Battle_FindReachableSortedGridDestination(self, b, 0xff, f2) != 0) return 3;
        }
        return 0;
    }
    j++;
    r = Battle_SelectAiAbilityTargetPositionAndMarkFailure(self, w.h, w.id, a, b, e2, f2, w.pr, w.pr + 2);
    if (r == -1) goto nx;
    if (r < -1) goto end;
    if (r != 1 && r != 2) goto nx;
    *out = w.h;
    return r;
nx:
    i++;
cd:
    if (i < l->h4) goto bd;
end:
    if (w.pr[0] == w.pr[2] && w.pr[1] == w.pr[3]) return 0;
    if (w.pr[2] != 0xff && (*(u32 *)(self + 0x11008) & 2) && f2 != 0) {
        u8 q2 = ((volatile u8 *)w.pr)[2];
        u8 q3 = w.pr[3];
        f2[0] = q2;
        f2[1] = q3;
        return 3;
    }
    return 0;
}
