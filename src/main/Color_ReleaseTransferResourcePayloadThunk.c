#include "types.h"

extern void Color_ReleaseTransferResourcePayload(void *s);

void Color_ReleaseTransferResourcePayloadThunk(void *s)
{
    Color_ReleaseTransferResourcePayload(s);
}
