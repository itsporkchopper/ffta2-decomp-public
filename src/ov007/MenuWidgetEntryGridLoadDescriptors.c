#include "resource_load_descriptor.h"

extern u8 gMenuWidgetEntryGridLoadResourceNameStorage[];

const ResourceLoadDescriptor gMenuWidgetEntryGridLoadDescriptors[2] = {
    { 1, 255, { 0, 0 }, (u32)gMenuWidgetEntryGridLoadResourceNameStorage },
    { 4, 6, { 0, 0 }, 0x0000000f },
};
