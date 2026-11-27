#include "types.h"
extern u32 Unit_GetProperty(u32, u32);
extern u32 UnitRoster_GetArray();
extern u32 Unit_FindByTemplate();
extern u32 Unit_FindFreeRecord();
extern void MI_CpuFill8();
extern void Unit_InitRecord();
extern void Unit_RerollDuplicateName();
extern u32 UnitData_GetProperty();
extern void Unit_PlaceInBattle();
typedef struct { u8 f0, f1; u8 p[12]; u16 fe; u32 rest[3]; } Q;
typedef struct { u32 w[7]; } Q2;
typedef struct { Q q; u8 f1c, f1d, f1e, f1f, f20; } S;
static inline BOOL z6(u32 a) { return Unit_GetProperty(a, 6) == 0; }
static inline BOOL nz4(u32 a) { return Unit_GetProperty(a, 4) != 0; }
static inline BOOL m8(u32 a, u32 m) { return (Unit_GetProperty(a, 8) & m) != 0; }
u32 Unit_FindOrCreateAndPlaceFromConfig(S *a)
{
    u32 h;
    s32 f;
    s32 i;
    u32 s4;
    u32 sw;
    s32 found;
    Q l;
    h = 0;
    f = h;
    if (a == 0) return 0;
    sw = a->f1f;
    s4 = a->f1e;
    switch (sw) {
    case 0:
        if (a->q.f0 == 0) {
            found = 0;
            h = UnitRoster_GetArray();
            i = 0;
            goto c1;
        b1:
            if (!z6(h)) {
                if (!m8(h, 8)) {
                    if (!m8(h, 0x200)) {
                        if (!nz4(h)) {
                            if (a->q.f1 == Unit_GetProperty(h, 6)) {
                                found = 1;
                                goto d1;
                            }
                        }
                    }
                }
            }
            i++;
            h += 0x11c;
        c1:
            if (i < 0x18) goto b1;
        d1:
            if (found != 0) goto end;
            f = 1;
            goto l1;
        } else {
            h = Unit_FindByTemplate(a->q.f0);
            if (h == 0) return h;
            goto end;
        }
    case 1:
    case 2:
    case 3:
    l1:
        h = Unit_FindFreeRecord(1);
        if (h == 0) return h;
    l2:
        MI_CpuFill8(&l, 0, 0x1c);
        *(Q2 *)&l = *(Q2 *)a;
        l.fe |= 0x10;
        Unit_InitRecord(h, &l);
        if (m8(h, 1) || m8(h, 4)) Unit_RerollDuplicateName(h, 1);
        if (f != 0) Unit_RerollDuplicateName(h, 1);
        break;
    case 4:
        if (UnitData_GetProperty(h, a->q.f1, 0x8d) != 0) {
            s4 = h;
            goto l1;
        }
        h = Unit_FindFreeRecord(2);
        if (h == 0) return h;
        MI_CpuFill8(&l, f, 0x1c);
        *(Q2 *)&l = *(Q2 *)a;
        l.fe |= 0x40;
        s4 = 0;
        Unit_InitRecord(h, &l);
        break;
    default:
        break;
    }
end:
    *(u8 *)(h + 8) = a->f20;
    Unit_PlaceInBattle(h, a->f1c, a->f1d, s4);
    return h;
}
