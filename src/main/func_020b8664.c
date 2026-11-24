#include "types.h"

typedef struct { u8 pad[3]; u8 n; } Rec;

extern s32 Unit_GetProperty(s32 o, s32 n);
extern Rec *AbilityData_GetRecord(s32 id);
extern s32 SaveData_GetByteVariable(s32 x);

static inline BOOL t1(s32 o) { return (Unit_GetProperty(o, 8) & 1) != 0; }
static inline BOOL t4(s32 o) { return (Unit_GetProperty(o, 8) & 4) != 0; }
static inline BOOL t8(s32 o) { return (Unit_GetProperty(o, 8) & 8) != 0; }
static inline BOOL t20(s32 o) { return (Unit_GetProperty(o, 8) & 0x20) != 0; }

s32 func_020b8664(s32 a, s32 b)
{
    Rec *rec;
    u32 v;
    s32 r;
    s32 n;
    s32 s6, s7, s8;

    rec = AbilityData_GetRecord(b);
    v = (u16)Unit_GetProperty(a, 0x29);
    r = 0;
    if (rec != 0 && (n = rec->n) != 0) {
        r = n;
        if (v == 0x357) {
            r = n << 1;
        } else if (v == 0x35e) {
            r = n >> 1;
        } else if (v == 0x36a) {
            r = n << 1;
        }
        if (t8(a)) {
            s7 = 0;
            s6 = 1;
            s8 = 0;
            if (!t1(a)) {
                if (!t4(a)) {
                    s8 = 1;
                }
            }
            if (s8 != 0) {
                if (!t20(a)) {
                    s7 = 1;
                }
            }
            if (s7 == 0) {
                if (Unit_GetProperty(a, 4) != 2) {
                    s6 = 0;
                }
            }
            if (s6 != 0) {
                if (SaveData_GetByteVariable(0x171) == 0x22) {
                    r = r >> 1;
                }
            }
        }
        if (r < 1) {
            r = 1;
        }
    }
    return r;
}
