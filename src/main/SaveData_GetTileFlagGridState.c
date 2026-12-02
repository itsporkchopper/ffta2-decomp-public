#include "save_data.h"
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
u8 *SaveData_GetTileFlagGridState(void) {
    return (u8 *)&SaveData_GetSecondaryBlockThunk()->tileFlagGrid;
}
