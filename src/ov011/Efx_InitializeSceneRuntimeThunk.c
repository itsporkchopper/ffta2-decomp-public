#include "types.h"

extern void Efx_InitializeSceneRuntime(void);

void Efx_InitializeSceneRuntimeThunk(void) {
    Efx_InitializeSceneRuntime();
}
