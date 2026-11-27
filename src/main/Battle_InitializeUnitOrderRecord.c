#include "types.h"

typedef struct O {
    u32 id;
    s16 h4;
    u8 b6, b7, b8, b9, ba;
} O;

extern s32 Unit_GetBattleSlotProperty(s32 a, s32 b);
extern s32 Unit_TestFlag(s32 a, s32 b);
extern u8 *Battle_GetContext(void);
extern u8 *SystemData_GetUnitFlagRecord(s32 a);
extern s32 Unit_GetFlagCounterIfSet(s32 a, s32 b, s32 c);

void Battle_InitializeUnitOrderRecord(O *o, s32 id)
{
    s32 t;
    o->id = id;
    o->h4 = Unit_GetBattleSlotProperty(id, 0x32);
    o->b9 = Unit_TestFlag(id, 4);
    t = *(s32 *)(Battle_GetContext() + 0xc918);
    o->ba = (t == id);
    o->b6 = Unit_GetFlagCounterIfSet(id, 0x16, SystemData_GetUnitFlagRecord(0x16)[7]);
    o->b7 = Unit_GetFlagCounterIfSet(id, 0x17, SystemData_GetUnitFlagRecord(0x17)[7]);
    o->b8 = Unit_GetFlagCounterIfSet(id, 0x18, SystemData_GetUnitFlagRecord(0x18)[7]);
}
