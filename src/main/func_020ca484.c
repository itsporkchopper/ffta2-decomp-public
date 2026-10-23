#include "types.h"

typedef struct { u16 h0, h2, h4, h6, h8, ha, hc, he; u8 b10, b11, b12, b13; u16 h14; s16 h16; } D;
extern D data_02131420;

void func_020ca484(s32 v)
{
    
    if (data_02131420.b10 == 0) return;
    data_02131420.h14 = v;
    if (v == 0) data_02131420.b13 = 1;
}
