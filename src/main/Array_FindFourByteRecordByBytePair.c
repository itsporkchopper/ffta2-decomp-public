#include "types.h"
typedef struct { u8 a, b, c, d; } FourByteRecord;
FourByteRecord *Array_FindFourByteRecordByBytePair(FourByteRecord *records, s32 recordCount, u32 firstByte, u32 secondByte)
{
    s32 i = 0;
    goto cond;
body:
    if (records->a == firstByte && records->b == secondByte) return records;
    i++;
    records++;
cond:
    if (i < recordCount) goto body;
    return 0;
}
