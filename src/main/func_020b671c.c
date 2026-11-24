#include "types.h"

typedef struct {
    u32 pad0 : 24;
    s32 f24 : 1;
} Fl;

typedef struct {
    u8 pad[0x20];
    u32 pad20 : 10;
    u32 b10 : 1;
    u32 pad11 : 11;
    u32 b22 : 1;
    u32 b23 : 1;
} Rec;

extern u32 Unit_GetProperty(void *w, s32 k);
extern s32 Unit_TestFlagSafe(void *w, u32 v);
extern Rec *AbilityData_GetRecord(s32 id);
extern s32 func_020b61b8(void *w, s32 id, s32 a, Fl *f, s32 *out);

static inline BOOL isz(void *r)
{
    return Unit_GetProperty(r, 6) == 0;
}

static inline BOOL c1(void *w)
{
    return (Unit_GetProperty(w, 8) & 1) != 0;
}

static inline BOOL c4(void *w)
{
    return (Unit_GetProperty(w, 8) & 4) != 0;
}

s32 func_020b671c(void *w, s32 id, s32 a, Fl *f, s32 *out)
{
    Rec *rec;
    s32 ok;

    if (isz(w)) {
        return 0;
    }
    if (id == 0) {
        return 0;
    }
    if (id >= 1 && id <= 0x335) {
        rec = AbilityData_GetRecord(id);
        if (f->f24) {
            if (Unit_TestFlagSafe(w, 0x21) || Unit_TestFlagSafe(w, 0xb) || Unit_TestFlagSafe(w, 0x20)) {
                return 0;
            }
            if (Unit_TestFlagSafe(w, 0x1e) || Unit_TestFlagSafe(w, 0x1d)) {
                if (!rec->b10) {
                    return 0;
                }
            }
            ok = 1;
            if (!c1(w)) {
                if (!c4(w)) {
                    ok = 0;
                }
            }
            if (ok) {
                if (!rec->b10) {
                    return 0;
                }
            }
        }
        if (rec->b22) {
            if (!rec->b23) {
                return 1;
            }
        }
    }
    return func_020b61b8(w, id, a, f, out);
}
