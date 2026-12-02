#include "resource_load_descriptor.h"

extern const u8 gUiWindowSegmentedTextLayoutLoadKeyStorage[];

// linker-alias: gUiWindowSegmentedTextLayoutLoadDescriptor gUiWindowSegmentedSequenceSoundPlayerLoadDescriptor 8 .rodata
const ResourceLoadDescriptor gUiWindowSegmentedSequenceSoundPlayerLoadDescriptor[2] = {
    {8, 0xff, {0, 0}, 0x2e},
    {1, 0xff, {0, 0}, (u32)gUiWindowSegmentedTextLayoutLoadKeyStorage},
};
