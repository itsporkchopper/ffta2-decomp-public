#include "types.h"

extern u8 *gClanPubWindow;
extern u32 gClanPubResourceLookupKeyStorage;
extern u32 ResourceLoad_GetFilePayloadByKey(u32 a, void *b);

u32 ClanPub_GetResource(void)
{
    if (gClanPubWindow == 0) {
        return 0;
    }
    return ResourceLoad_GetFilePayloadByKey(*(u32 *)(gClanPubWindow + 0x2d4), &gClanPubResourceLookupKeyStorage);
}
