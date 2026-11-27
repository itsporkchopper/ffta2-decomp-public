#include "types.h"
typedef struct { u8 pad[0xc]; u16 hc; u16 he; } A;
typedef struct { u8 pad[0x20]; u32 lo : 2; u32 f : 1; } B;
extern A *SystemData_GetAbilityVisualEntry(s32 k);
extern B *AbilityData_GetRecord(s32 k);
extern s32 Unit_TestFlagSafe(u32 o, s32 k);
extern u32 Unit_GetDataProperty(u32 o, s32 k);
extern s32 Unit_TestFlag(u32 o, s32 k);
u32 Unit_GetAbilityResultAnimationId(u32 o, s32 k)
{
    A *a = SystemData_GetAbilityVisualEntry(k);
    B *b = AbilityData_GetRecord(k);
    if (Unit_TestFlagSafe(o, 2) != 0) return 0xff;
    if (Unit_GetDataProperty(o, 0x8b) != 0) {
        if (b->f) return 0x13;
    }
    if (Unit_TestFlag(o, 9) != 0 || Unit_TestFlag(o, 0x18) != 0) {
        if (a->he != 0x13) return 0xff;
    }
    return a->he;
}
