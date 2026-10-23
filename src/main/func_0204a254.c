#include "types.h"
typedef struct { u32 a, b, c, d; } E;
extern E data_021298dc[];
extern void func_02049d74(E *e);
void func_0204a254(u32 i)
{
    func_02049d74(&data_021298dc[i]);
}
