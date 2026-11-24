#include "types.h"
typedef struct { u32 f0, f4, f8, fc; } G;
extern G gMenuGraphicsControl;
void func_02101ba0(u32 a)
{
    gMenuGraphicsControl.fc = a;
}
