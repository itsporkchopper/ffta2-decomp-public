#include "types.h"
extern void Mem_Free(s32);
void UiResource_FreeRequestBuffer(s32 *o) {
    if (o[1] == 0) {
        return;
    }
    Mem_Free(o[1]);
    o[1] = 0;
}
