#include "types.h"
extern void CARDi_LockResource(u32, u32);
void CARD_LockBackup(u32 a) {
    CARDi_LockResource(a, 2);
}
