#include "types.h"
typedef struct { u8 pad[0x14]; u32 lo : 15; u32 f : 1; } B;
extern B *Unit_GetProperty(u32 o, s32 k);
void Unit_ResetEquipmentRecoveryUse(u32 o)
{
    Unit_GetProperty(o, 1)->f = 0;
}
