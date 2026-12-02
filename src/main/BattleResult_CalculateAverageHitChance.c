#include "types.h"
extern s32 _s32_div_f(s32, s32);
#pragma opt_strength_reduction off
#pragma opt_propagation off
u8 BattleResult_CalculateAverageHitChance(u8 *effectResults, s32 n)
{
    s32 v;
    s32 off;
    s32 i;
    s32 sum = 0;
    s32 cnt;
    if (n == 0) return 0;
    cnt = sum;
    i = sum;
    goto cond;
body:
    off = i * 0x2c;
    i++;
    if (*(s32 *)(effectResults + 4 + off) != 0) cnt++;
    sum += *(s32 *)(effectResults + 4 + off);
cond:
    if (i < n) goto body;
    if (cnt != 0) {
        v = _s32_div_f(sum * 100, cnt);
        if (v < 100) sum = 1;
        else sum = v / 100;
    }
    return sum;
}
