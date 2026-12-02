#include "resource_load_descriptor.h"

extern const char gUiWindowUnitSummaryLayoutLoadKeyStorage[];
const ResourceLoadDescriptor gUiWindowUnitSummaryLoadDescriptors[5] = {
    { 1, 255, { 0, 0 }, (u32)gUiWindowUnitSummaryLayoutLoadKeyStorage },
    { 3, 5, { 0, 0 }, 0x00000001 },
    { 3, 5, { 0, 0 }, 0x0000000b },
    { 3, 5, { 0, 0 }, 0x00000009 },
    { 3, 5, { 0, 0 }, 0x0000002d },
};
