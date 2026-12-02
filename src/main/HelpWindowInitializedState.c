#include "types.h"

// linker-alias: gHelpWindowRequestUpdateComplete gHelpWindowMessageFlagNineSourceStorage 0x1 .data
// linker-alias: gHelpWindowRequestUpdateCompleteUnreferencedStorage gHelpWindowMessageFlagNineSourceStorage 0x2 .data
// linker-alias: gHelpWindowResourceAllocationPointer gHelpWindowMessageFlagNineSourceStorage 0x4 .data
// linker-alias: gHelpWindowObjectId gHelpWindowMessageFlagNineSourceStorage 0x8 .data

typedef struct {
    u8 messageWindowFlagNine;
    u8 requestUpdateComplete;
    u8 reserved[2];
    s32 glyphUploadBufferAddress;
    s32 windowObjectId;
} HelpWindowInitializedState;

HelpWindowInitializedState gHelpWindowMessageFlagNineSourceStorage = { 1, 1, { 0, 0 }, -1, -1 };
