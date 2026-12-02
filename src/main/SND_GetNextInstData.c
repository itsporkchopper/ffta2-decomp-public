#include "types.h"
typedef struct { u16 h[5]; } H5;
typedef struct { u16 h[6]; } H6;
u32 SND_GetNextInstData(u8 *bankData, u8 *instData, u32 *position) {
    u32 recordOffset;
    u32 record;
    s32 recordType;
    while (position[0] < *(u32 *)(bankData + 0x38)) {
        record = *(u32 *)(bankData + 0x3c + position[0] * 4);
        recordType = record & 0xff;
        instData[0] = record;
        recordOffset = record >> 8;
        switch (recordType) {
        case 1: case 2: case 3: case 4: case 5:
            *(H5 *)(instData + 2) = *(H5 *)(bankData + recordOffset);
            position[0]++;
            return 1;
        case 0x10: {
            u8 *p = bankData + recordOffset;
            while (position[1] < (u32)(p[1] - p[0] + 1)) {
                *(H6 *)instData = *(H6 *)(p + position[1] * 12 + 2);
                position[1]++;
                return 1;
            }
            break;
        }
        case 0x11: {
            u8 *p = bankData + recordOffset;
            while (position[1] < 8) {
                if (p[position[1]] == 0) break;
                *(H6 *)instData = *(H6 *)(p + position[1] * 12 + 8);
                position[1]++;
                return 1;
            }
            break;
        }
        default:
            break;
        }
        position[0]++;
        position[1] = 0;
    }
    return 0;
}
