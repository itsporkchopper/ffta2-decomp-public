#include "types.h"
extern BOOL CTRDG_IsExisting(void);
extern u32 CTRDGi_GetAgbMakerCodeAtInit(void);
u32 CTRDG_GetAgbMakerCode(void) {
    u32 r = 0;
    if (CTRDG_IsExisting() != 0) {
        r = CTRDGi_GetAgbMakerCodeAtInit();
    }
    return r;
}
