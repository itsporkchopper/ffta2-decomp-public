#include "types.h"
extern void CARDi_UnlockResource(u32, u32);
extern void OS_UnlockCard(void);
void CARD_UnlockRom(u32 a) {
    OS_UnlockCard();
    CARDi_UnlockResource(a, 1);
}
