#include "types.h"
#pragma opt_lifetimes off

extern u32 Unit_GetBattleSlotProperty(u32 o, s32 k);
extern void *UnitActor_GetUnit();
extern void Map_GetTileInfo(void *v, u32 a, u32 b);
extern s32 Map_GetTileHeightForMovementProfile(void *r, void *v);
extern u32 Unit_GetDataProperty(void *o, u32 k);
extern s32 abs(s32 a);
extern void *Battle_GetContext(void);
extern u32 UnitActorManager_FindActorCoveringTile(void *a, u32 b, u32 c);
extern u32 Unit_GetProperty(void *o, u32 k);
extern s32 func_020621f8(void *a);
extern s32 func_02062228(void *a, void *b);
extern s32 Map_AreWorldPositionsSurfaceConnected(s16 a, s16 b, s16 c, s16 d, void *r);
extern void UnitActor_ConvertPathToAirborneCommands(void *s, void *buf);

typedef struct {
    u32 a, b, c;
} V;

typedef struct {
    u8 pad[0xc];
    u32 fc;
} O;

static inline BOOL bit20(void *t)
{
    return (Unit_GetProperty(t, 8) & 0x20) != 0;
}

void UnitActor_AnnotateMovementPath(O *self, u8 *buf, s32 x, s32 y, s32 flag)
{
    u8 *p;
    s32 r5, r6;
    u32 r7;
    s32 r8;
    u8 *rec;
    V nxt, cur;
    u32 sp18;
    s32 sp14, sp10, sp0c;
    u8 b2, b3;

    rec = (u8 *)Unit_GetBattleSlotProperty(self->fc, 0x45);
    sp18 = (u8)Unit_GetBattleSlotProperty((u32)UnitActor_GetUnit(self), 0x30);
    Map_GetTileInfo(&cur, x, y);
    sp14 = Map_GetTileHeightForMovementProfile(rec, &cur);
    r8 = 0;
    r7 = rec[0];
    if (flag != 0) {
        r7 = Unit_GetDataProperty(UnitActor_GetUnit(self), 0x5b);
    }
    p = buf;
    goto cond;
body:
    b2 = p[2];
    b3 = p[3];
    sp0c = 0;
    r5 = (s8)(b2 - x);
    r6 = (s8)(b3 - y);
    Map_GetTileInfo(&nxt, b2, b3);
    sp10 = Map_GetTileHeightForMovementProfile(rec, &nxt);
    if (r5 == 0 && r6 == 0 && r7 != 3) {
        p[1] = (p == buf) ? 0x50 : 0x51;
        p[0] = sp18;
        goto L54;
    }
    if (abs(r5) > 1 || abs(r6) > 1) {
        sp0c = 1;
    }
    if (r5 < 0) {
        p[0] = 1;
    } else if (r5 > 0) {
        p[0] = 2;
    } else if (r6 < 0) {
        p[0] = 3;
    } else if (r6 > 0) {
        p[0] = 0;
    }
    sp18 = p[0];
    switch (r7) {
    case 2:
        if (r8 == 0) {
            if (UnitActorManager_FindActorCoveringTile((u8 *)Battle_GetContext() + 0x1b8 + 0x9c00, x, y) != 0) {
                void *r5v = UnitActor_GetUnit();
                if (bit20(r5v) || (func_020621f8(r5v) == 0 && func_02062228(UnitActor_GetUnit(self), r5v) != 0)) {
                    p[1] = 2;
                    r8 = 1;
                }
            }
            if (rec[1] == 4) {
                if (nxt.b & 0x20000005) r8 = 1;
            } else {
                if (nxt.b & 0x20000215) r8 = 1;
            }
        }
    case 0:
    case 1:
        if (rec[1] == 4) {
            p[1] = sp0c ? 0x20 : 0;
            if (r7 == 2) {
                if (abs(sp10 - sp14) > 0x20) r8 = 1;
            }
        } else if (sp0c != 0) {
            if (r7 != 2) {
                p[1] = 1;
            } else {
                p[1] = 0x10;
                r8 = 1;
            }
        } else if (r8 != 0) {
            p[1] = 0x11;
        } else if (Map_AreWorldPositionsSurfaceConnected(x * 32 + 0x10, y * 32 + 0x10, p[2] * 32 + 0x10, p[3] * 32 + 0x10, rec) != 0) {
            p[1] = 0;
        } else if (abs((sp10 - sp14) / 16) <= 1) {
            p[1] = 2;
        } else if (r7 != 2) {
            p[1] = 4;
        } else {
            p[1] = 0x10;
            r8 = 1;
        }
        break;
    case 3:
        if (p == buf) {
            p[1] = 0x30;
        } else if (p[5] == 0xff) {
            p[1] = 0x31;
        } else {
            p[1] = 0x32;
        }
        break;
    default:
        return;
    }
L54:
    sp14 = sp10;
    x = p[2];
    y = p[3];
    cur = nxt;
    p += 4;
cond:
    if (p[1] != 0xff) goto body;
    p[0] = sp18;
    if (r8 != 0) {
        UnitActor_ConvertPathToAirborneCommands(self, buf);
    }
}
