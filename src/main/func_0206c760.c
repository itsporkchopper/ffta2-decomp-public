#include "types.h"
typedef struct { u8 pad[0xc91c]; u32 f91c; } G;
extern G *Battle_GetContext(void);
extern void func_020e7098(void);
extern void func_0206c800(s32, s32, s32, s32);
extern void BattleCalc_Release(void *);
extern void func_020827f8(void *, u32, s32, s32);
extern void *Unit_GetProperty(s32, s32);
extern void BattleSlot_UpdateDerivedProperties(void *);
extern void func_0207270c(u32);
extern void func_020e70fc(void);
extern void func_020e70ac(void);
void func_0206c760(s32 a, s32 b, s32 c, s32 d)
{
    func_020e7098();
    func_0206c800(a, b, c, d);
    BattleCalc_Release((u8 *)Battle_GetContext() + 0xc46c);
    {
        G *g1 = Battle_GetContext();
        G *g2 = Battle_GetContext();
        func_020827f8(g1, g2->f91c, 0, 0);
    }
    BattleSlot_UpdateDerivedProperties(Unit_GetProperty(a, 1));
    func_0207270c(Battle_GetContext()->f91c);
    Battle_GetContext()->f91c = 0;
    func_020e70fc();
    func_020e70ac();
}
