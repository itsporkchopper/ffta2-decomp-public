#include "types.h"
void SND_GetFirstInstDataPos(u32 *position) {
    volatile u32 t[2];
    position[0] = 0;
    t[0] = 0;
    t[1] = 0;
    position[1] = 0;
}
