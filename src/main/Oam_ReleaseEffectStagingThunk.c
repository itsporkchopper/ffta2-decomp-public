#include "types.h"

extern void Oam_ReleaseEffectStaging(void);

void Oam_ReleaseEffectStagingThunk(void)
{
    Oam_ReleaseEffectStaging();
}
