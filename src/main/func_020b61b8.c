#include "types.h"

typedef struct {
    u8 pad0[4];
    u16 h4;
    u8 b6;
    u8 b7;
    u8 pad8[4];
} Ent;

typedef struct { u8 v; u8 pad[11]; } B12;
typedef struct { u16 v; u8 pad[10]; } H12;

typedef struct {
    u32 pad : 8;
    u32 flags : 8;
} Fl;

typedef struct {
    u8 pad[8];
    u16 h8;
} Rec;

extern s32 ItemAbility_BuildLearningRows(void *o, u32 h, s32 k, void *buf);
extern Rec *AbilityData_GetRecord(s32 id);
extern u32 Unit_GetProperty(void *o, s32 k);
extern u8 *Unit_GetAbilityProgressPointer(void *o, s32 id, s32 a, u32 t, void *p, s32 x, s32 y);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
s32 func_020b61b8(u8 *o, s32 id, s32 a, Fl *f, s32 *out)
{
    u32 pad;
    u32 buf14;
    Ent e[3];
    s32 i, j, n;
    u8 *r;
    u8 b;

    if (f->flags == 0) {
        return 1;
    }
    if (f->flags & 1) {
        i = 0;
        goto icond;
    ibody:
        {
            u16 h = *(u16 *)(o + 0x44 + i * 2);
            if (h != 0) {
                n = ItemAbility_BuildLearningRows(o, h, 3, e);
                j = 0;
                goto jcond;
            jbody:
                if (((B12 *)((u8 *)e + 6))[j].v != 0 || ((B12 *)((u8 *)e + 7))[j].v != 0) {
                    if (id == ((H12 *)((u8 *)e + 4))[j].v) {
                        return 1;
                    }
                }
                j++;
            jcond:
                if (j < n) goto jbody;
            }
        }
        i++;
    icond:
        if (i < 5) goto ibody;
    }
    if (id >= 1 && id <= 0x335) {
        if (AbilityData_GetRecord(id)->h8 == 0x87) {
            return 0;
        }
    }
    if ((f->flags & 0xe) == 0) goto z;
    r = Unit_GetAbilityProgressPointer(o, id, a, Unit_GetProperty(o, 6) & 0xff, &buf14, 0, 0);
    if (r == 0) {
        if (out != 0) {
            *out = 1;
        }
        return 0;
    }
    if (f->flags & 8) {
        if (out != 0) {
            if ((r[0] & 0x80) == 0) {
                *out = 1;
            }
        }
        return 1;
    }
    b = r[0];
    if (f->flags & 4) {
        if (b != 0) {
            if (out != 0) {
                if ((b & 0x80) == 0) {
                    *out = 1;
                }
            }
            return 1;
        }
        if (out != 0) {
            *out = 1;
        }
        return 0;
    }
    if (b & 0x80) {
        return 1;
    }
    return 0;
z:
    return 0;
}
