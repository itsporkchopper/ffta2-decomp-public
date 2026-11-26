#include "types.h"

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u8 pad4[0x3c - 4];
} Ent;

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u8 pad4[0x1c - 4];
} Loc;

extern u8 gMenuConstructedUnit[];
extern Ent *func_020cbac8(void);
extern void MI_CpuFill8(void *, s32, s32);
extern s32 func_02091aac(void);
extern void func_020963e8(void *, void *);
extern u8 UnitRoster_CalculateBiasedGrowthAverage(s32);
extern void Unit_InitRecord(void *, void *);
extern void Unit_RerollDuplicateName(void *, s32);
extern void func_02096098(void *, void *);

void MenuUnitList_InitializeTemplateUnit(void) {
    Loc l;
    Loc *lp;
    Ent *base = func_020cbac8();
    Ent *e;
    u8 *d = gMenuConstructedUnit;
    lp = &l;
    MI_CpuFill8(lp, 0, 0x1c);
    e = base + func_02091aac();
    func_020963e8(lp, e);
    lp->b3 = UnitRoster_CalculateBiasedGrowthAverage(0);
    if (lp->b3 < e->b2) lp->b3 = e->b2;
    if (lp->b3 > e->b3) lp->b3 = e->b3;
    Unit_InitRecord(d, lp);
    Unit_RerollDuplicateName(d, 0);
    func_02096098(d, e);
}
