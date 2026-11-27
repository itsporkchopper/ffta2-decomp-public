#include "types.h"

typedef struct { u8 pad[0x10]; u16 f10; u8 f12, f13, f14; } T;
typedef struct { u32 f0; u32 f4; T *f8; } S;
typedef struct { u8 pad[0xa]; u16 fa; } P;
typedef struct { u8 pad[4]; s16 **f4; } A;

extern S *EventScript_CreateTask(s32, s32, s32, void *);
extern void EventScript_UpdateChoiceWindowTask(void);
extern s32 UnitData_GetProperty(u8, u8, s32);
extern void EventScript_EnsureChoiceFaceTexture(s32, s32);
extern P *Unit_ResolveSelector(u8);
extern s32 Unit_GetProperty(void *, s32);
extern void func_020bc948(void);
extern s32 Unit_GetDirection(void *);
extern s32 Unit_GetDataProperty(void *, s32);

static inline BOOL zero6(void *t)
{
    return Unit_GetProperty(t, 6) == 0;
}

static inline BOOL bit8(void *t, s32 m)
{
    return (Unit_GetProperty(t, 8) & m) != 0;
}

S *EventScript_CreateChoiceWindowTask(A *a, u8 *b, s32 c)
{
    S *s;
    T *t;
    s = EventScript_CreateTask(0x18, (s32)EventScript_UpdateChoiceWindowTask, **(s16 **)((u8 *)a + 4), a);
    t = s->f8;
    t->f10 = b[2] | (b[3] << 8);
    if (c != 0) {
        s32 r;
        t->f12 = b[6] & 0xf;
        t->f13 = (b[6] >> 4) & 1;
        r = UnitData_GetProperty(b[4], b[5], (((b[6] >> 5) & 3) == 1) ? 0x50 : 0x4f);
        if (t->f13 != 0) {
            if (r == 0) t->f13 = 0;
        }
        if (t->f13 != 0) {
            EventScript_EnsureChoiceFaceTexture(r, (t->f12 & 1) != 0);
        }
    } else {
        P *p;
        u8 fl;
        t->f12 = b[5] & 0xf;
        t->f13 = (b[5] >> 4) & 1;
        t->f14 = (b[5] >> 5) & 1;
        p = Unit_ResolveSelector(b[4]);
        fl = bit8(p, 1);
        if (b[4] >= 0xf8) {
            s32 r7 = 0;
            s32 r8 = 0;
            if (!bit8(p, 1)) {
                if (!bit8(p, 4)) r8 = 1;
            }
            if (r8 != 0) {
                if (!bit8(p, 0x20)) r7 = 1;
            }
            if (r7 != 0) {
                func_020bc948();
                p->fa |= 2;
            }
        }
        if ((b[5] >> 7) & 1) fl = (b[5] >> 6) & 1;
        if (t->f12 == 0xf) {
            if (zero6(p)) goto one;
            switch (Unit_GetDirection(p)) {
            case 0: t->f12 = 1; break;
            case 2: t->f12 = 0; break;
            case 3: t->f12 = 2; break;
            case 1: t->f12 = 3; break;
            default: t->f12 = 1; break;
            }
            goto done;
        one:
            t->f12 = 1;
        done:;
        }
        if (t->f13 != 0) {
            if (Unit_GetDataProperty(p, fl ? 0x50 : 0x4f) == 0) t->f13 = 0;
        }
        if (t->f13 != 0) {
            EventScript_EnsureChoiceFaceTexture(Unit_GetDataProperty(p, fl ? 0x50 : 0x4f), (t->f12 & 1) != 0);
        }
    }
    return s;
}
