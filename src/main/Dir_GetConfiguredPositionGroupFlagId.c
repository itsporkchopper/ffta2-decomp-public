#include "types.h"
typedef struct { u16 v; u8 pad[14]; } E;
extern E gDirFirstPositionGroupFlagId[];
u16 Dir_GetConfiguredPositionGroupFlagId(s32 i) {
    return gDirFirstPositionGroupFlagId[i].v;
}
