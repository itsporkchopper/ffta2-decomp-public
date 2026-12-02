#include "types.h"
s32 ObjShapeSize_GetHeight(s32 shapeAndSize)
{
    switch (shapeAndSize) {
    case 0x00000000: case 0x00004000: case 0x40004000: return 0x8;
    case 0x00008000: case 0x40000000: case 0x80004000: return 0x10;
    case 0x80008000: case 0xc0004000: case 0x80000000: case 0x40008000: return 0x20;
    case 0xc0000000: case 0xc0008000: return 0x40;
    }
    return shapeAndSize;
}
