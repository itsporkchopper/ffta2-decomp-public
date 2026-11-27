#include "types.h"
typedef struct { u8 pad[0x14]; u32 lo : 15; u32 f : 1; } B;
extern BOOL Unit_CanTriggerEquipmentRecovery(u32 o);
extern B *Unit_GetProperty(u32 o, s32 k);
void Unit_RecordEquipmentRecoveryUse(u32 o)
{
    if (!Unit_CanTriggerEquipmentRecovery(o)) return;
    Unit_GetProperty(o, 1)->f = 1;
}
