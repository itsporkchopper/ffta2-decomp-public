#include "types.h"
#pragma opt_propagation off
typedef struct { u16 v; u8 pad[14]; } E;
extern const u8 gDirFirstPositionGroupPrimaryX[];
extern const u8 gDirFirstPositionGroupPrimaryY[];
extern const E gDirFirstPositionGroupFlagId[];
extern s32 SaveData_GetFlag(u32 v);
s32 Dir_ReadPositionAndTestFlag(u8 *out, s32 i) {
    u8 x = gDirFirstPositionGroupPrimaryX[(u32)i * 16u];
    u8 y = gDirFirstPositionGroupPrimaryY[(u32)i * 16u];
    out[0] = x;
    out[1] = y;
    return SaveData_GetFlag(gDirFirstPositionGroupFlagId[(u32)i].v);
}
