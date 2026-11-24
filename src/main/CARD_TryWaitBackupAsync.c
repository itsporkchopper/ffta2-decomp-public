#include "types.h"
extern BOOL CARDi_TryWaitAsync(void);
BOOL CARD_TryWaitBackupAsync(void) {
    return CARDi_TryWaitAsync();
}
