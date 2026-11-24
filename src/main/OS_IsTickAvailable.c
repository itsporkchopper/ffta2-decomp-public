#include "types.h"
extern u16 gOsTickState;
u16 OS_IsTickAvailable(void) {
    return gOsTickState;
}
