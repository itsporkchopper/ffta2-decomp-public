#include "types.h"

typedef struct {
    u8 pad0[0x94];
    u8 h94[4];
    u32 a98;
    u32 a9c;
    u32 aa0;
    u32 aa4;
    s32 aa8;
    s32 aac;
    s32 ab0;
    s32 ab4;
    s32 ab8;
    s32 abc;
    s32 n : 4;
    u32 f4 : 1;
    u32 f5 : 1;
    u32 f6 : 1;
} S;

extern S gSndPlayers[];

typedef struct {
    u8 tileInfoValid;
    u8 tileHeight;
    u8 b2;
    u8 b3;
    u32 tileFlags;
    u8 slopeHeightDelta;
    u8 slopeDirectionCode;
    u8 ba;
    u8 bb;
} MapSurfaceConnectionTileInfoView;

u32 Map_GetTileSurfaceConnectionFlags(MapSurfaceConnectionTileInfoView *firstTileInfo, MapSurfaceConnectionTileInfoView *secondTileInfo, s8 deltaTileX, s8 deltaTileY)
{
    u32 firstTileFlags = firstTileInfo->tileFlags;
    u32 connectionFlags = 0;
    u32 secondTileFlags;
    if (firstTileFlags & 2) {
        connectionFlags |= 0x8000;
    }
    secondTileFlags = secondTileInfo->tileFlags;
    if (secondTileFlags & 2) {
        connectionFlags |= 0x4000;
    }
    if ((firstTileFlags & 0x40) != 0 && (secondTileFlags & 0x40) != 0) {
        u32 firstSlopeDirection = firstTileInfo->slopeDirectionCode;
        u32 secondSlopeDirection = secondTileInfo->slopeDirectionCode;
        u32 secondTileHeight;
        u32 firstTileHeight;
        if (firstSlopeDirection != secondSlopeDirection) {
            return connectionFlags;
        }
        secondTileHeight = secondTileInfo->tileHeight;
        firstTileHeight = firstTileInfo->tileHeight;
        if (firstTileHeight == secondTileHeight) {
            if (firstTileInfo->slopeHeightDelta != secondTileInfo->slopeHeightDelta) {
                return connectionFlags;
            }
            switch (firstSlopeDirection) {
            case 0:
            case 2:
                if (deltaTileY != 0) {
                    return connectionFlags;
                }
                break;
            case 1:
            case 3:
                if (deltaTileX != 0) {
                    return connectionFlags;
                }
                break;
            }
            return connectionFlags | 3;
        }
        if (firstTileHeight > secondTileHeight) {
            if (secondTileHeight != firstTileHeight - firstTileInfo->slopeHeightDelta) {
                return connectionFlags;
            }
        } else {
            if (firstTileHeight != secondTileHeight - secondTileInfo->slopeHeightDelta) {
                return connectionFlags;
            }
        }
        switch (firstSlopeDirection) {
        case 0:
        case 2:
            if (deltaTileX != 0) {
                return connectionFlags;
            }
            break;
        case 1:
        case 3:
            if (deltaTileY != 0) {
                return connectionFlags;
            }
            break;
        }
        return connectionFlags | 3;
    } else if ((firstTileFlags & 0x40) != 0) {
        u32 secondTileHeight = secondTileInfo->tileHeight;
        u32 firstTileHeight = firstTileInfo->tileHeight;
        if (firstTileHeight == secondTileHeight) {
            switch (firstTileInfo->slopeDirectionCode) {
            case 0:
                if (deltaTileX != 0 || deltaTileY < 0) {
                    return connectionFlags;
                }
                break;
            case 1:
                if (deltaTileY != 0 || deltaTileX > 0) {
                    return connectionFlags;
                }
                break;
            case 2:
                if (deltaTileX != 0 || deltaTileY > 0) {
                    return connectionFlags;
                }
                break;
            case 3:
                if (deltaTileY != 0 || deltaTileX < 0) {
                    return connectionFlags;
                }
                break;
            }
            return connectionFlags | 1;
        }
        if (secondTileHeight != firstTileHeight - firstTileInfo->slopeHeightDelta) {
            return connectionFlags;
        }
        switch (firstTileInfo->slopeDirectionCode) {
        case 0:
            if (deltaTileX != 0 || deltaTileY > 0) {
                return connectionFlags;
            }
            break;
        case 1:
            if (deltaTileY != 0 || deltaTileX < 0) {
                return connectionFlags;
            }
            break;
        case 2:
            if (deltaTileX != 0 || deltaTileY < 0) {
                return connectionFlags;
            }
            break;
        case 3:
            if (deltaTileY != 0 || deltaTileX > 0) {
                return connectionFlags;
            }
            break;
        }
        return connectionFlags | 1;
    } else if ((secondTileFlags & 0x40) != 0) {
        if (Map_GetTileSurfaceConnectionFlags(secondTileInfo, firstTileInfo, -deltaTileX, -deltaTileY) & ~0xc000) {
            connectionFlags |= 2;
        }
        return connectionFlags;
    } else {
        if (firstTileInfo->tileHeight == secondTileInfo->tileHeight) {
            connectionFlags |= 4;
        }
        return connectionFlags;
    }
}
