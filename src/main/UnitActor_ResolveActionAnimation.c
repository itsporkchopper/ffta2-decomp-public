#include "types.h"
typedef struct { u16 t; u8 pad[6]; u16 h8; } S;
extern S *ItemData_GetRecord(s32 id);
extern u32 UnitActor_GetUnit(u32 o);
extern s32 func_02065d80(u32 o);
u32 UnitActor_ResolveActionAnimation(u32 o, s32 op, s32 id, s32 mode, u16 *o1, u16 *o2)
{
    S *s;
    *o1 = 0;
    *o2 = 0;
    switch (op) {
    case 0xffff:
        if (id == 0) {
            switch (mode) {
            case 0: return 0xb;
            case 1: return 0xc;
            case 2: return 0xd;
            default: return 0xff;
            }
        }
        s = ItemData_GetRecord(id);
        *o1 = s->h8;
        switch (mode) {
        case 0: *o2 = 0; break;
        case 2: *o2 = 2; break;
        default: *o2 = 1; break;
        }
        switch (s->t) {
        case 14:
            switch (mode) {
            case 0: return 0xb;
            case 2: return 0xd;
            default: return 0xc;
            }
        case 1: case 2: case 3: case 4: case 5:
        case 7: case 8: case 9:
            switch (mode) {
            case 0: return 0x21;
            case 2: return 0x23;
            default: return 0x22;
            }
        case 6: case 10:
            switch (mode) {
            case 0: return 0x24;
            case 2: return 0x26;
            default: return 0x25;
            }
        case 15: case 16: case 17:
            switch (mode) {
            case 0: return 0x27;
            case 2: return 0x29;
            default: return 0x28;
            }
        case 11: case 12: case 13: case 18:
        case 21: case 22: case 23: case 25:
            switch (mode) {
            case 0: return 0x2a;
            case 2: return 0x2c;
            default: return 0x2b;
            }
        case 19: case 20:
            switch (mode) {
            case 0: return 0x2d;
            case 2: return 0x2f;
            default: return 0x2e;
            }
        case 24:
            return 0xf;
        default:
            return 0xc;
        }
    case 0xfffd:
        if (id == 0) return 0x44;
        *o2 = 5;
        s = ItemData_GetRecord(id);
        *o1 = s->h8;
        switch (s->t) {
        case 14:
            return 0x44;
        case 1: case 2: case 3: case 4: case 5:
        case 7: case 8: case 9:
            return 0x45;
        case 6: case 10:
            return 0x46;
        case 15: case 16: case 17:
            return 0x47;
        case 11: case 12: case 13: case 18:
        case 21: case 22: case 23: case 25:
            return 0x48;
        case 19: case 20:
            return 0x2e;
        case 24:
            return 0xf;
        default:
            return 0xc;
        }
    case 0xfffc:
        if (id == 0) return 0x41;
        s = ItemData_GetRecord(id);
        *o1 = s->h8;
        *o2 = 4;
        return 0x41;
    case 0xfffb:
        if (id == 0) return 9;
        s = ItemData_GetRecord(id);
        *o1 = s->h8;
        *o2 = 3;
        return 9;
    case 0xfffa:
        if (func_02065d80(UnitActor_GetUnit(o)) == 0) return 0x42;
        return 0x23;
    case 0xff:
    case 0xfffe:
        return 0xff;
    case 0xfff9:
        if (id != 0) {
            s = ItemData_GetRecord(id);
            *o1 = s->h8;
            *o2 = 6;
        }
        return 0x32;
    default:
        return op;
    }
}
