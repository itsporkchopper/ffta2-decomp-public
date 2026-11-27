#include "types.h"
typedef struct { u8 p[3]; u8 f3; } P;
extern P *ResourceLoad_GetEntryTemplateData(void);
extern u32 Unit_GetProperty(void *, u32);
u8 UiWindow_CalculateEntryUnitGrowthGain(s32 a, void *b, u32 c)
{
    P *p;
    if (a == 0) return 0;
    switch (c) { case 4: case 5: case 6: return 0; }
    p = ResourceLoad_GetEntryTemplateData();
    if (p != 0) {
        u32 v = Unit_GetProperty(b, 0xe) & 0xff;
        if (v > p->f3) {
            a -= (a * (s32)((v - p->f3) & 0xff)) / 10;
        }
    }
    if (a <= 0) a = 1;
    return a;
}