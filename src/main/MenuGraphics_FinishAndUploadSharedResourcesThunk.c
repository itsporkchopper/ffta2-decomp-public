#include "types.h"
extern s32 MenuGraphics_FinishAndUploadSharedResources(void);

s32 MenuGraphics_FinishAndUploadSharedResourcesThunk(void)
{
    return MenuGraphics_FinishAndUploadSharedResources();
}
