#include "resource_load_descriptor.h"

extern u8 gClanPubEntryHeaderDslKeyStorage[];

const ResourceLoadDescriptor gClanPubEntryHeaderResourceLoadDescriptor[1] = {
    { 1, 255, { 0, 0 }, (u32)gClanPubEntryHeaderDslKeyStorage },
};
