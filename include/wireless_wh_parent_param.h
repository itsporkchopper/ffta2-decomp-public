#ifndef FFTA2_WIRELESS_WH_PARENT_PARAM_H
#define FFTA2_WIRELESS_WH_PARENT_PARAM_H

#include "types.h"

typedef struct {
    u32 gameInfoAddress;
    u16 gameInfoLength;
    u8 reserved06[2];
    u32 gameGroupId;
    u16 tgid;
    u16 config0e;
    u16 config10;
    u16 config12;
    u16 keySharingEnabled;
    u16 config16;
    u16 beaconPeriod;
    u8 bytes1aTo32[0x18];
    u16 channel;
    u16 parentMaxDataSize;
    u16 childMaxDataSize;
    u8 bytes38To40[8];
} WhParentParam;

typedef char WhParentParamSizeCheck[(sizeof(WhParentParam) == 0x40) ? 1 : -1];

extern WhParentParam gWhParentParam;

#endif
