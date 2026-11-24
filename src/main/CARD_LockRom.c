#include "types.h"
extern void CARDi_LockResource(u32, u32);
extern void OS_LockCard(u32);
void CARD_LockRom(u32 a) {
    CARDi_LockResource(a, 1);
    OS_LockCard(a);
}
