#include "types.h"
extern void Efx_UpdateSceneRuntime(void);
void Efx_UpdateFrameTask(void) {
    Efx_UpdateSceneRuntime();
}
