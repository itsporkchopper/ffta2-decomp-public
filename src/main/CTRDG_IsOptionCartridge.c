#include "types.h"
extern BOOL CTRDG_IsExisting(void);
extern u32 CTRDGi_IsAgbCartridgeAtInit(void);
BOOL CTRDG_IsOptionCartridge(void) {
    if (CTRDG_IsExisting() != 0) {
        if (CTRDGi_IsAgbCartridgeAtInit() == 0) return 1;
    }
    return 0;
}
