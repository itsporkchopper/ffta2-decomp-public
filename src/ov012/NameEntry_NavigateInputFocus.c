#include "types.h"

typedef struct { u8 a; u8 b; u8 c; } E3;
typedef struct { E3 e[2]; } L6;
typedef struct { u8 t[3]; } L3;
typedef struct { u8 b[16]; } B16;

typedef struct {
    u8 pad[0x86];
    u8 f86;
    u8 pad2[0x90 - 0x87];
    u8 f90;
    u8 pad3[3];
    u16 f94;
    u16 f96;
    u8 pad4[0x1e4 - 0x98];
    void *a;
    u32 pad5[3];
    void *d;
} O;

extern u8 data_ov012_0213746c[];
extern B16 data_ov012_02137545;
extern void NameEntry_GetKeyboardGridDimensions(void *, s32 *, s32 *);
extern s32 NameEntry_GetTextCursorIndex(void *);
extern void NameEntry_SetInputFocus(O *, u32, s32);
extern void Sound_PlayMenuEffect(u32);

#pragma opt_strength_reduction off
u32 NameEntry_NavigateInputFocus(O *o, u32 idx, u32 kind, u32 dir, s32 val)
{
    B16 tab;
    s32 A, B;
    L6 l;
    L3 m;
    s32 r10, r4, r5;
    u8 *pa, *pb;

    l = *(L6 *)(data_ov012_0213746c + 0xd0);
    m = *(L3 *)(data_ov012_0213746c + 0xd6);
    tab = data_ov012_02137545;
    if (idx == kind) return 0;
    NameEntry_GetKeyboardGridDimensions(o->a, &A, &B);
    switch (idx) {
    case 0:
        if (kind == 2) {
            if (val < 0 || val >= 2) return 0;
            if (o->f90 == 0) {
                r4 = o->f94;
                o->f90 = 5;
            } else {
                r4 = l.e[val].c;
                if (r4 >= A) r4 = A - 1;
            }
            switch (dir) {
            case 2:
                r5 = B - 1;
                break;
            case 3:
                r5 = 0;
                break;
            default:
                return 0;
            }
        } else if (kind == 1) {
            if (val < 0 || val >= 3) return 0;
            if (o->f90 == 0) {
                r5 = o->f96;
                o->f90 = 5;
            } else {
                r5 = m.t[val];
                if (r5 >= B) r5 = B - 1;
            }
            switch (dir) {
            case 0:
                r4 = A - 1;
                break;
            case 1:
                r4 = 0;
                break;
            default:
                return 0;
            }
        } else if (kind == 3) {
            if (o->f90 == 0) {
                r5 = o->f96;
                o->f90 = 5;
            } else {
                r5 = tab.b[val];
                if (r5 >= B) r5 = B - 1;
            }
            switch (dir) {
            case 0:
                r4 = A - 1;
                break;
            case 1:
                r4 = 0;
                break;
            default:
                return 0;
            }
        }
        r10 = r4 | (r5 << 16);
        break;
    case 1:
        r10 = o->f86;
        switch (kind) {
        case 0:
            o->f94 = val;
            o->f96 = val >> 16;
            o->f90 = kind;
            break;
        case 2:
            *(s32 *)&o->f94 = val;
            o->f90 = kind;
            break;
        }
        break;
    case 2:
        switch (kind) {
        case 0:
            r4 = (u16)val;
            r5 = (u16)(val >> 16);
            r10 = -1;
            val = 0;
            goto cond;
        body:
            if (r4 >= l.e[val].a && r4 <= ((E3 *)&l.e[0].b)[val].a) {
                r10 = val;
                goto done;
            }
            val++;
        cond:
            if (val < 2) goto body;
        done:
            if (r10 == -1) return 0;
            o->f90 = 0;
            o->f94 = r4 & 0xff;
            o->f96 = r5 & 0xff;
            break;
        case 1:
        case 3:
            switch (dir) {
            case 0:
                r10 = 1;
                break;
            case 1:
                r10 = 0;
                break;
            case 2:
            case 3:
                return 0;
            }
            o->f90 = 5;
            break;
        }
        break;
    case 3:
        r10 = NameEntry_GetTextCursorIndex(o->d);
        switch (kind) {
        case 0:
            o->f94 = val;
            o->f96 = val >> 16;
            o->f90 = kind;
            break;
        case 2:
            *(s32 *)&o->f94 = val;
            o->f90 = kind;
            break;
        }
        break;
    default:
        return 0;
    }
    NameEntry_SetInputFocus(o, idx, r10);
    Sound_PlayMenuEffect(8);
    return 1;
}
#pragma opt_strength_reduction reset
