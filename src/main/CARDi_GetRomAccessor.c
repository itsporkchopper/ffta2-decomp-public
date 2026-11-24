#include "types.h"
extern void CARDi_ReadCard(void);
void *CARDi_GetRomAccessor(void) {
    return (void *)CARDi_ReadCard;
}
