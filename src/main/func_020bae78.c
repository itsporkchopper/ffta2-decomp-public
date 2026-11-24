#include "types.h"
extern u32 Unit_GetProperty(u8 *o, u32 m);
extern u8 *func_020cb0ac(s32 id);
extern u8 *func_020cb0fc(s32 id);
extern u8 *AbilityData_GetRecord(s32 id);
static inline BOOL z(u8 *o) {
    return Unit_GetProperty(o, 6) == 0;
}
static inline BOOL fl(u8 *o, s32 i) {
    if (i < 0) i = 0;
    else if (i > 0xc7) i = 0xc7;
    return (((u8 *)(o + i))[0x52] & 0x80) != 0;
}
BOOL func_020bae78(u8 *o, s32 id) {
    u8 *a = 0;
    u8 *b = 0;
    u8 *c = 0;
    s32 v;
    u32 t;
    if (z(o)) return 0;
    if (id >= 0x336 && id <= 0x336 + 0x1c) {
        a = func_020cb0ac(id);
    } else if (id >= 0x353 && id <= 0x353 + 0x27) {
        b = func_020cb0fc(id);
    } else {
        c = AbilityData_GetRecord(id);
    }
    if (a != 0) {
        v = a[1];
    } else if (b != 0) {
        v = b[1];
    } else if (c != 0) {
        t = Unit_GetProperty(o, 5) & 0xff;
        if (c[0x24] != 0) {
            if (t != c[0x24]) return 0;
            if (fl(o, c[0x25])) return 1;
        }
        if (c[0x26] != 0) {
            if (t != c[0x26]) return 0;
            if (fl(o, c[0x27])) return 1;
        }
        if (c[0x28] != 0) {
            if (t != c[0x28]) return 0;
            if (fl(o, c[0x29])) return 1;
        }
        if (c[0x2a] != 0) {
            if (t != c[0x2a]) return 0;
            if (fl(o, c[0x2b])) return 1;
        }
        if (c[0x2c] != 0) {
            if (t != c[0x2c]) return 0;
            if (fl(o, c[0x2d])) return 1;
        }
        if (c[0x2e] != 0) {
            if (t != c[0x2e]) return 0;
            if (fl(o, c[0x2f])) return 1;
        }
        return 0;
    }
    return fl(o, v);
}
