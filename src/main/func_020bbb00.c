#include "types.h"
typedef struct { u8 pad[0x20]; u32 f20_0 : 22; u32 b22 : 1; u32 b23 : 1; u32 rest : 8; } Rec;
extern u8 *func_020cb0ac(s32 id);
extern u8 *func_020cb0fc(s32 id);
extern Rec *AbilityData_GetRecord(s32 id);
extern u8 *func_020cb190(s32 id);
extern s32 UnitType_TestJobLabelCompatibility(s32 a, s32 b, s32 c, s32 d, s32 *out);
extern s32 AbilityEntry_TestUnitCompatibility(s32 a, s32 b, s32 c, s32 d, s32 e, s32 *f);
s32 func_020bbb00(s32 a, s32 b, s32 c, s32 id, s32 s0, s32 s1, u32 *s2, s32 *s3) {
    u8 *r;
    Rec *q;
    u8 *c8;
    s32 v;
    if (id == 0) return -1;
    if (s2 != 0) *s2 = 0;
    if (s3 != 0) *s3 = 0;
    if (id >= 0x336 && id <= 0x336 + 0x1c) {
        r = func_020cb0ac(id);
        if (s2 != 0) *s2 = r[0];
        if (b != 0 && s1 != 0 && s0 != 0) {
            if (UnitType_TestJobLabelCompatibility(b, c, s1, s0 & 0xff, s3) == 0) return -1;
        }
        return r[1];
    }
    if (id >= 0x353 && id <= 0x353 + 0x27) {
        r = func_020cb0fc(id);
        if (s2 != 0) *s2 = r[0];
        if (b != 0 && s1 != 0 && s0 != 0) {
            if (UnitType_TestJobLabelCompatibility(b, c, s1, s0 & 0xff, s3) == 0) return -1;
        }
        return r[1];
    }
    if (id >= 1 && id <= 0x335) {
        if (b == 0) return 0x334 - 0x335;
        q = AbilityData_GetRecord(id);
        c8 = func_020cb190(s0);
        v = AbilityEntry_TestUnitCompatibility(a, b, c, s1, s0, s3);
        if (q->b22) {
            if (!q->b23) return -2;
        }
        {
            u8 *t = (u8 *)q;
            if (t[0x24] != 0 && b == t[0x24]) {
                if (s2 != 0) *s2 = c8[9];
                if (v != 0) return t[0x25];
            }
            if (t[0x26] != 0 && b == t[0x26]) {
                if (s2 != 0) *s2 = c8[9];
                if (v != 0) return t[0x27];
            }
            if (t[0x28] != 0 && b == t[0x28]) {
                if (s2 != 0) *s2 = c8[9];
                if (v != 0) return t[0x29];
            }
            if (t[0x2a] != 0 && b == t[0x2a]) {
                if (s2 != 0) *s2 = c8[9];
                if (v != 0) return t[0x2b];
            }
            if (t[0x2c] != 0 && b == t[0x2c]) {
                if (s2 != 0) *s2 = c8[9];
                if (v != 0) return t[0x2d];
            }
            if (t[0x2e] != 0 && b == t[0x2e]) {
                if (s2 != 0) *s2 = c8[9];
                if (v != 0) return t[0x2f];
            }
        }
    }
    return -1;
}
