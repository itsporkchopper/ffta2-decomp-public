#include "types.h"
typedef struct { u16 v; u8 pad[14]; } E;
extern E data_02119bd4[];
u16 Dir_GetConfiguredPositionGroupFlagId(s32 i) {
    return data_02119bd4[i].v;
}
