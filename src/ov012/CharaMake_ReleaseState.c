#include "types.h"

extern u32 *gCharaMakeState;
extern void UiResource_FreeLoadedData(u32);
extern void Mem_Free(void *);

void CharaMake_ReleaseState(void) {
    u32 *p = gCharaMakeState;
    if (p == 0) return;
    if (p[0] != 0) {
        UiResource_FreeLoadedData(p[0]);
        p[0] = 0;
    }
    Mem_Free(p);
    gCharaMakeState = 0;
}
